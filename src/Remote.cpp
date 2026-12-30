// Prerequisites for the headers below, matching the unity build's include
// order (see Mqtt.cpp).
#include "WordClockState.h"
#include "WordClockTypes/ClockType.hpp"

#include "Remote/Remote.h"

Remote remoteMaintenance;

#ifndef ESP8266

void Remote::begin() {}
void Remote::loop() {}
void Remote::runPendingUpdate() {}
bool Remote::connected() const { return false; }
const char *Remote::status() const { return "nicht verfügbar"; }

#else

#include "Led.h"
#include "Remote/RemoteCa.h"
#include "Remote/RemoteLogic.h"
#include "WebPageAdapter.h"
#include <ArduinoJson.h>
#include <ESP8266HTTPClient.h>
#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <Updater.h>
#include <WiFiClientSecureBearSSL.h>
#include <cstddef>
#include <memory>
#include <time.h>

extern Led led;
extern ClockType *usedClockType;

namespace {

constexpr char HOST[] = "mqtt.noahprojects.de";
constexpr uint16_t PORT = 8883;
constexpr char PROVISION_USER[] = "provision";
constexpr char PROVISION_PASSWORD[] = "wordclock-provision";
constexpr uint32_t INFO_INTERVAL_MS = 5 * 60 * 1000;
constexpr time_t VALID_TIME = 1700000000; // before that, TLS dates fail
constexpr uint16_t MQTT_BUFFER = 768;     // fits info and an ota command
constexpr uint8_t QUEUE_SIZE = 3;

// Created in begin(): the TLS client allocates its BearSSL stack (~6 KB) in
// its constructor, which a clock without a CA should not pay for.
BearSSL::WiFiClientSecure *tls = nullptr;
BearSSL::X509List *trustAnchor = nullptr;
PubSubClient *mqtt = nullptr;

char id[12];
const char *state = "aus";
bool mflnConfirmed = false;
uint8_t failures = 0;
uint32_t nextAttempt = 0;
uint32_t lastInfo = 0;
bool provisionNext = false;
bool infoAfterSet = false;

char queue[QUEUE_SIZE][34];
uint8_t queued = 0;

bool otaPending = false;
String otaUrl;
char otaMd5[33];
String otaError;

// The clock's normal operation leaves only a few KB of heap, far too little
// for a TLS download. An update therefore restarts the clock and runs at the
// very start of setup(), before the clock allocates its working memory. The
// request lives in RTC memory: it survives the restart but not a power loss,
// and it is cleared before the download starts, so a failed or interrupted
// update can only ever lead to a normal boot of the old firmware.
struct OtaRtc {
    uint32_t magic;
    uint32_t pending;
    char md5[36];
    char error[28];
    char url[160];
    uint32_t crc;
};
constexpr uint32_t OTA_RTC_MAGIC = 0x57434f31;
// The first 128 bytes of RTC user memory carry the bootloader's command to
// install a new firmware (see Esp.cpp), so the request lives behind them.
constexpr uint32_t OTA_RTC_OFFSET = 32;

uint32_t otaCrc(const OtaRtc &r) {
    const uint8_t *b = reinterpret_cast<const uint8_t *>(&r);
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < offsetof(OtaRtc, crc); i++) {
        h = (h ^ b[i]) * 16777619u;
    }
    return h;
}

bool otaRtcRead(OtaRtc &r) {
    return ESP.rtcUserMemoryRead(OTA_RTC_OFFSET,
                                 reinterpret_cast<uint32_t *>(&r), sizeof(r)) &&
           r.magic == OTA_RTC_MAGIC && r.crc == otaCrc(r);
}

void otaRtcWrite(OtaRtc &r) {
    r.magic = OTA_RTC_MAGIC;
    r.crc = otaCrc(r);
    ESP.rtcUserMemoryWrite(OTA_RTC_OFFSET, reinterpret_cast<uint32_t *>(&r),
                           sizeof(r));
}

void topic(char (&out)[40], const char *suffix) {
    snprintf(out, sizeof(out), "wcf/%s/%s", id, suffix);
}

void publishEvent(const char *type, const char *result,
                  const char *detail = nullptr) {
    StaticJsonDocument<192> doc;
    doc["type"] = type;
    doc["state"] = result;
    if (detail) {
        doc["detail"] = detail;
    }
    char buf[192];
    serializeJson(doc, buf);
    char t[40];
    topic(t, "event");
    mqtt->publish(t, buf);
}

void publishInfo() {
    StaticJsonDocument<512> doc;
    doc["fw"] = FW_RELEASE;
    doc["ip"] = WiFi.localIP().toString();
    doc["ssid"] = WiFi.SSID();
    doc["rssi"] = WiFi.RSSI();
    doc["uptime"] = millis() / 1000;
    doc["heap"] = ESP.getFreeHeap();
    doc["maxblock"] = ESP.getMaxFreeBlockSize();
    JsonObject settings = doc.createNestedObject("settings");
    char hex[8];
    remote::hsbToHex(G.color[Foreground], hex);
    settings["color"] = hex;
    JsonObject bri = settings.createNestedObject("brightness");
    bri["h6"] = G.h6;
    bri["h8"] = G.h8;
    bri["h12"] = G.h12;
    bri["h16"] = G.h16;
    bri["h18"] = G.h18;
    bri["h20"] = G.h20;
    bri["h22"] = G.h22;
    bri["h24"] = G.h24;
    settings["ap_mode"] =
        remote::apModeName(static_cast<uint8_t>(G.accessPoint.mode));
    char buf[MQTT_BUFFER - 64];
    const size_t len = serializeJson(doc, buf);
    char t[40];
    topic(t, "info");
    mqtt->publish(t, reinterpret_cast<const uint8_t *>(buf), len, true);
    lastInfo = millis();
}

void scheduleRetry(const char *why) {
    state = why;
    nextAttempt = millis() + remote::backoffMs(failures);
    if (failures < 255) {
        failures++;
    }
}

// The modes whose WebSocket command takes a colour (see webSocketEvent);
// anything else, idle included, shows the word clock.
uint8_t colorCommand() {
    switch (G.prog) {
    case COMMAND_MODE_DIGITAL_CLOCK:
    case COMMAND_MODE_COLOR:
    case COMMAND_MODE_SECONDS:
    case COMMAND_MODE_SCROLLINGTEXT:
    case COMMAND_MODE_SYMBOL:
        return G.prog;
    default:
        return COMMAND_MODE_WORD_CLOCK;
    }
}

bool readSlot(JsonObjectConst bri, const char *key, uint8_t &slot) {
    JsonVariantConst v = bri[key];
    if (v.isNull()) {
        return true;
    }
    if (!v.is<int>() || v.as<int>() < 0 || v.as<int>() > 100) {
        return false;
    }
    slot = v.as<int>();
    return true;
}

// Validates everything first: a set with one bad field changes nothing.
void handleSet(JsonObjectConst settings) {
    char payloads[QUEUE_SIZE][34];
    uint8_t count = 0;

    if (settings.containsKey("color")) {
        HsbColor c;
        if (!remote::hexToHsb(settings["color"] | "", c)) {
            publishEvent("set", "error", "color");
            return;
        }
        char p[22];
        remote::colorPayload(colorCommand(), c, G.effectBri, G.effectSpeed, p);
        strlcpy(payloads[count++], p, sizeof(payloads[0]));
    }
    if (settings.containsKey("brightness")) {
        JsonObjectConst bri = settings["brightness"];
        uint8_t h[8] = {G.h6, G.h8, G.h12, G.h16, G.h18, G.h20, G.h22, G.h24};
        static const char *const keys[8] = {"h6",  "h8",  "h12", "h16",
                                            "h18", "h20", "h22", "h24"};
        for (uint8_t i = 0; i < 8; i++) {
            if (!readSlot(bri, keys[i], h[i])) {
                publishEvent("set", "error", "brightness");
                return;
            }
        }
        remote::brightnessPayload(h, G.effectBri, payloads[count++]);
    }
    if (settings.containsKey("ap_mode")) {
        const int mode = remote::apModeFromName(settings["ap_mode"] | "");
        if (mode < 0) {
            publishEvent("set", "error", "ap_mode");
            return;
        }
        char p[10];
        remote::accessPointPayload(mode, p);
        strlcpy(payloads[count++], p, sizeof(payloads[0]));
    }
    if (count == 0 || queued + count > QUEUE_SIZE) {
        publishEvent("set", "error", count == 0 ? "empty" : "busy");
        return;
    }
    memcpy(queue[queued], payloads, sizeof(payloads[0]) * count);
    queued += count;
    publishEvent("set", "ok");
}

// One payload per pass: ClockWork applies G.conf in its own loop, so the next
// command must wait until it has been consumed.
void drainQueue() {
    if (G.conf != COMMAND_IDLE) {
        return;
    }
    if (queued == 0) {
        if (infoAfterSet) {
            infoAfterSet = false;
            publishInfo();
        }
        return;
    }
    char payload[34];
    strlcpy(payload, queue[0], sizeof(payload));
    queued--;
    memmove(queue[0], queue[1], sizeof(queue[0]) * queued);
    webSocketEvent(0, WStype_TEXT, reinterpret_cast<uint8_t *>(payload),
                   strlen(payload));
    infoAfterSet = true;
}

// Three white flashes at 30 %, which the power supplies handle for all LEDs.
void wink() {
    const uint16_t pixels = usedClockType->numPixelsOnStrip();
    for (uint8_t i = 0; i < 3; i++) {
        for (uint16_t p = 0; p < pixels; p++) {
            led.setPixel(p, HsbColor(0.f, 0.f, 0.3f));
        }
        led.show();
        delay(400);
        for (uint16_t p = 0; p < pixels; p++) {
            led.clearPixel(p);
        }
        led.show();
        delay(400);
    }
    parametersChanged = true; // redraw the clock face
}

bool isMd5(const char *s) {
    return s && strlen(s) == 32 && strspn(s, "0123456789abcdef") == 32;
}

void callback(char *, byte *payload, unsigned int length) {
    StaticJsonDocument<384> doc;
    if (deserializeJson(doc, payload, length)) {
        publishEvent("cmd", "error", "json");
        return;
    }
    const char *name = doc["cmd"];
    switch (remote::parseCmd(name)) {
    case remote::Cmd::Wink:
        wink();
        publishEvent("wink", "ok");
        break;
    case remote::Cmd::Reboot:
        publishEvent("reboot", "ok");
        delay(500);
        ESP.restart();
        break;
    case remote::Cmd::Set:
        handleSet(doc["settings"]);
        break;
    case remote::Cmd::Ota: {
        const char *url = doc["url"];
        const char *md5 = doc["md5"];
        if (!url || strncmp(url, "https://", 8) != 0 || !isMd5(md5) ||
            strlen(url) >= sizeof(OtaRtc::url)) {
            publishEvent("ota", "error", "arguments");
            break;
        }
        otaUrl = url;
        strlcpy(otaMd5, md5, sizeof(otaMd5));
        otaPending = true;
        publishEvent("ota", "progress", doc["version"] | "start");
        break;
    }
    default:
        publishEvent(name ? name : "cmd", "error", "unknown");
    }
}

void onConnected() {
    failures = 0;
    state = "verbunden";
    char t[40];
    topic(t, "state");
    mqtt->publish(t, "online", true);
    topic(t, "cmd");
    mqtt->subscribe(t, 1);
    publishInfo();
    if (otaError.length()) {
        publishEvent("ota", "error", otaError.c_str());
        otaError = "";
    }
}

void provision() {
    provisionNext = false;
    // Own client id: a shared one would let anyone with the public provision
    // login kick the clock's session.
    char clientId[16];
    snprintf(clientId, sizeof(clientId), "p-%s", id);
    if (!mqtt->connect(clientId, PROVISION_USER, PROVISION_PASSWORD)) {
        scheduleRetry("Anmeldung fehlgeschlagen");
        return;
    }
    StaticJsonDocument<128> doc;
    doc["id"] = id;
    doc["password"] = G.remote.password;
    doc["fw"] = FW_RELEASE;
    char buf[128];
    serializeJson(doc, buf);
    char t[40];
    snprintf(t, sizeof(t), "wcf/provision/%s", id);
    mqtt->publish(t, buf);
    mqtt->loop();
    mqtt->disconnect();
    state = "angemeldet, warte auf Zugang";
    nextAttempt = millis() + 3000;
}

void attempt() {
    // The broker negotiates MFLN; a failed probe is a connection problem, and
    // 16 KB records without it would not fit next to the clock's own RAM use.
    if (!mflnConfirmed && !tls->probeMaxFragmentLength(HOST, PORT, 512)) {
        scheduleRetry("nicht erreichbar");
        return;
    }
    mflnConfirmed = true;
    tls->setBufferSizes(512, 512);
    tls->setX509Time(time(nullptr));

    if (provisionNext) {
        provision();
        return;
    }
    char will[40];
    topic(will, "state");
    if (mqtt->connect(id, id, G.remote.password, will, 1, true, "offline")) {
        onConnected();
        return;
    }
    const int rc = mqtt->state();
    if (rc == MQTT_CONNECT_BAD_CREDENTIALS || rc == MQTT_CONNECT_UNAUTHORIZED) {
        // Unknown or not yet approved: (re)announce, first time right away.
        provisionNext = true;
        if (failures == 0) {
            failures = 1;
            nextAttempt = millis();
            return;
        }
        scheduleRetry("wartet auf Freigabe");
        return;
    }
    scheduleRetry("nicht erreichbar");
}

// Hands the update over to the restarted clock (see OtaRtc).
void runOta() {
    otaPending = false;
    OtaRtc r;
    memset(&r, 0, sizeof(r));
    strlcpy(r.url, otaUrl.c_str(), sizeof(r.url));
    strlcpy(r.md5, otaMd5, sizeof(r.md5));
    r.pending = 1;
    otaRtcWrite(r);
    char t[40];
    topic(t, "state");
    mqtt->publish(t, "offline", true); // a clean disconnect sends no will
    mqtt->loop();
    mqtt->disconnect();
    delay(200);
    ESP.restart();
}

constexpr uint16_t CHUNK = 2048;

// One ranged GET into buf. Returns the HTTP code; on 206 `got` is the number of
// bytes read and `total` the size of the whole file, on a redirect `location`
// is set. A 16 KB TLS record would not fit into the clock's memory (the server
// does not negotiate smaller ones), but a server cannot send a record larger
// than the data of a 2 KB range.
int rangeGet(HTTPClient &http, BearSSL::WiFiClientSecure &tls,
             const String &url, uint32_t from, uint8_t *buf, String &location,
             uint32_t &total, uint32_t &got) {
    if (!http.begin(tls, url)) {
        return -100;
    }
    http.addHeader("Range",
                   "bytes=" + String(from) + "-" + String(from + CHUNK - 1));
    static const char *keys[] = {"Location", "Content-Range"};
    http.collectHeaders(keys, 2);
    const int code = http.GET();
    if (code == 301 || code == 302 || code == 303 || code == 307 ||
        code == 308) {
        location = http.header("Location");
    } else if (code == HTTP_CODE_PARTIAL_CONTENT) {
        const String range = http.header("Content-Range");
        total = range.substring(range.lastIndexOf('/') + 1).toInt();
        const int len = http.getSize();
        got = 0;
        if (len <= 0 || len > CHUNK) {
            http.end();
            return -101;
        }
        got = http.getStream().readBytes(buf, len);
        if (got != static_cast<uint32_t>(len)) {
            http.end();
            return -102;
        }
    }
    http.end(); // keeps the connection for the next range if the server allows
    return code;
}

// Runs in the clean boot: WiFi from the stored credentials, then the download.
// Returns the reason it failed; success restarts into the new firmware.
String downloadFirmware(const char *startUrl, const char *md5) {
    WiFi.persistent(false);
    WiFi.mode(WIFI_STA);
    WiFi.begin();
    for (uint8_t i = 0; i < 60 && WiFi.status() != WL_CONNECTED; i++) {
        delay(500);
    }
    if (WiFi.status() != WL_CONNECTED) {
        return "wifi";
    }
    const uint32_t block = ESP.getMaxFreeBlockSize();
    if (block < 14000) {
        return "heap " + String(block);
    }
    BearSSL::WiFiClientSecure tls;
    // Integrity comes from the MD5 sent over the authenticated MQTT channel.
    tls.setInsecure();
    tls.setBufferSizes(6144, 512);
    HTTPClient http;
    http.setTimeout(15000);
    std::unique_ptr<uint8_t[]> buf(new uint8_t[CHUNK]);
    String url = startUrl, location;
    uint32_t total = 0, got = 0;
    int code = 0;
    // Follow the redirects by hand: the final (signed) URL is then used for all
    // ranges without asking the first host again.
    for (uint8_t hop = 0; hop < 4; hop++) {
        code = rangeGet(http, tls, url, 0, buf.get(), location, total, got);
        if (code < 300 || code >= 400) {
            break;
        }
        tls.stop();
        if (location.startsWith("/")) { // relative: same host
            location = url.substring(0, url.indexOf('/', 8)) + location;
        }
        url = location;
    }
    if (code != HTTP_CODE_PARTIAL_CONTENT || total == 0) {
        return "http " + String(code) + " s" + String(tls.getLastSSLError()) +
               " b" + String(block);
    }
    if (!Update.begin(total)) {
        return Update.getErrorString();
    }
    Update.setMD5(md5);
    uint32_t offset = 0;
    uint8_t tries = 0;
    while (true) {
        if (Update.write(buf.get(), got) != got) {
            Update.end(true);
            return Update.getErrorString();
        }
        offset += got;
        if (offset >= total) {
            break;
        }
        // A failed range is asked for again on a fresh connection.
        while (true) {
            code = rangeGet(http, tls, url, offset, buf.get(), location, total,
                            got);
            if (code == HTTP_CODE_PARTIAL_CONTENT) {
                tries = 0;
                break;
            }
            tls.stop();
            if (++tries >= 4) {
                Update.end(true);
                return "range " + String(code) + " @" + String(offset);
            }
        }
    }
    if (!Update.end()) {
        return Update.getErrorString();
    }
    OtaRtc none;
    memset(&none, 0, sizeof(none));
    otaRtcWrite(none);
    ESP.restart();
    return "";
}

} // namespace

void Remote::begin() {
    remote::deviceId(ESP.getChipId(), id);
    OtaRtc r;
    if (otaRtcRead(r) && r.error[0]) {
        otaError = r.error; // reported once the broker connection is up
    }
    memset(&r, 0, sizeof(r));
    otaRtcWrite(r);
    if (strlen_P(REMOTE_CA_PEM) == 0) {
        state = "keine CA";
        return;
    }
    String pem = FPSTR(REMOTE_CA_PEM);
    trustAnchor = new BearSSL::X509List(pem.c_str());
    tls = new BearSSL::WiFiClientSecure();
    tls->setTrustAnchors(trustAnchor);
    tls->setTimeout(5000); // connecting blocks the clock's loop
    mqtt = new PubSubClient(*tls);
    mqtt->setSocketTimeout(5);
    mqtt->setServer(HOST, PORT);
    mqtt->setBufferSize(MQTT_BUFFER);
    mqtt->setCallback(callback);
    state = "getrennt";
}

void Remote::runPendingUpdate() {
    OtaRtc r;
    if (!otaRtcRead(r) || !r.pending) {
        return;
    }
    r.url[sizeof(r.url) - 1] = 0;
    r.md5[sizeof(r.md5) - 1] = 0;
    char url[sizeof(r.url)];
    char md5[sizeof(r.md5)];
    strlcpy(url, r.url, sizeof(url));
    strlcpy(md5, r.md5, sizeof(md5));
    // Cleared first: whatever goes wrong, the next boot is a normal one.
    r.pending = 0;
    strlcpy(r.error, "interrupted", sizeof(r.error));
    otaRtcWrite(r);
    const String err = downloadFirmware(url, md5);
    strlcpy(r.error, err.c_str(), sizeof(r.error));
    otaRtcWrite(r);
    ESP.restart();
}

void Remote::loop() {
    if (!trustAnchor || WiFi.status() != WL_CONNECTED) {
        return;
    }
    if (otaPending) {
        runOta();
        return;
    }
    if (mqtt->connected()) {
        mqtt->loop();
        drainQueue();
        if (millis() - lastInfo > INFO_INTERVAL_MS) {
            publishInfo();
        }
        return;
    }
    if (time(nullptr) < VALID_TIME) {
        state = "warte auf Uhrzeit";
        return;
    }
    if (static_cast<int32_t>(millis() - nextAttempt) < 0) {
        return;
    }
    attempt();
}

bool Remote::connected() const { return mqtt && mqtt->connected(); }

const char *Remote::status() const { return state; }

#endif
