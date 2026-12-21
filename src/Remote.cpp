// Prerequisites for the headers below, matching the unity build's include
// order (see Mqtt.cpp).
#include "WordClockState.h"
#include "WordClockTypes/ClockType.hpp"

#include "Remote/Remote.h"

Remote remoteMaintenance;

#ifndef ESP8266

void Remote::begin() {}
void Remote::loop() {}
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
        if (!url || strncmp(url, "https://", 8) != 0 || !isMd5(md5)) {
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

void runOta() {
    otaPending = false;
    char t[40];
    topic(t, "state");
    mqtt->publish(t, "offline", true); // a clean disconnect sends no will
    mqtt->disconnect();
    tls->stop(); // frees the MQTT TLS buffers for the download
    state = "Update läuft";
    nextAttempt = millis();

    // 16 KB RX buffer plus BearSSL and the updater's 4 KB need one large block.
    const uint32_t block = ESP.getMaxFreeBlockSize();
    if (block < 22000) {
        otaError = "heap " + String(block);
        otaUrl = "";
        return;
    }

    BearSSL::WiFiClientSecure download;
    // Integrity comes from the MD5 sent over the authenticated MQTT channel.
    download.setInsecure();
    download.setBufferSizes(16384, 512); // GitHub does not negotiate MFLN
    HTTPClient http;
    http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
    if (!http.begin(download, otaUrl)) {
        otaError = "begin";
    } else {
        const int code = http.GET();
        const int size = http.getSize();
        if (code != HTTP_CODE_OK || size <= 0) {
            otaError = "http " + String(code);
        } else if (!Update.begin(size)) {
            otaError = Update.getErrorString();
        } else {
            Update.setMD5(otaMd5);
            const size_t written = Update.writeStream(*http.getStreamPtr());
            if (written == static_cast<size_t>(size) && Update.end()) {
                http.end();
                ESP.restart();
            }
            otaError = Update.getErrorString();
            Update.end(true);
        }
        http.end();
    }
    otaUrl = "";
}

} // namespace

void Remote::begin() {
    remote::deviceId(ESP.getChipId(), id);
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
