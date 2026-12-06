#include "Network.h"

#include "AccessPoint.h"
#include "Config.h" // WIFI_VERBOSE, MANUAL_WIFI_SETTINGS, CP_*, AP_* ...
#include <DNSServer.h>
#include <WiFiManager.h>

#if defined(ESP8266)
#include <ESP8266mDNS.h>
#include <lwip/netif.h>
#include <lwip/udp.h>
#elif defined(ESP32)
#include <ESPmDNS.h>
#include <esp_netif.h>
#endif

namespace {
// The WiFiManager instance is an implementation detail of Network and is not
// used outside this translation unit.
WiFiManager wifiManager(Serial);

Network::TimeHandler portalSetTime;
Network::SettingsRenderer portalRenderSettings;
Network::SettingsApplier portalApplySettings;

std::vector<const char *> portalMenu = {"wifi", "custom", "info",
                                        "exit", "sep",    "update"};

const char PORTAL_TIME_SCRIPT[] =
    "<script>(function(){var x=new XMLHttpRequest();"
    "x.open('GET','/clocktime?t='+Math.floor(Date.now()/1000));"
    "x.send();})();</script>";

const char PORTAL_MENU_HTML[] =
    "<form action='/clock' method='get'><button class='g'>Uhr ohne WLAN "
    "einstellen</button></form><br/>";

constexpr time_t MIN_VALID_TIME = 1700000000;

//------------------------------------------------------------------------------
// Persistent access point
//------------------------------------------------------------------------------

// 4.3.2.1 instead of 192.168.4.1: it can never collide with the home network's
// subnet, and Android only shows the captive-portal prompt reliably for a
// non-private gateway address.
const IPAddress AP_IP(4, 3, 2, 1);
const IPAddress AP_NETMASK(255, 255, 255, 0);
constexpr uint8_t DNS_PORT = 53;
constexpr uint16_t DHCP_SERVER_PORT = 67;
constexpr uint32_t AP_CHECK_INTERVAL_MS = 1000;
constexpr uint32_t AP_AFTER_BOOT_MS = AP_AFTER_BOOT_MINUTES * 60UL * 1000UL;
// Short WiFi hiccups should not open the fallback access point.
constexpr uint32_t AP_WIFI_LOST_DELAY_MS = 30UL * 1000UL;

// While the station is not connected but has a network configured, the SDK
// keeps searching for it on every channel. The ESP8266 has a single radio
// that the access point shares, so clients see the access point but can't
// finish joining while the radio hops away. The search is therefore held for
// most of the time and only runs in short windows.
constexpr uint32_t STA_SEARCH_WINDOW_MS = 15UL * 1000UL;
constexpr uint32_t STA_SEARCH_HOLD_MS = 2UL * 60UL * 1000UL;

DNSServer dnsServer;

struct {
    uint8_t mode = 0;
    char ssid[33] = {0};
    char password[65] = {0};
    bool active = false;
    uint8_t channel = 0;
    uint32_t lastCheck = 0;
    uint32_t wifiLostSince = 0;
    bool restartPending = false;
} ap;

#if defined(ESP8266)
WiFiEventHandler apClientJoined;
WiFiEventHandler apClientLeft;

void registerAccessPointLogging() {
    apClientJoined = WiFi.onSoftAPModeStationConnected(
        [](const WiFiEventSoftAPModeStationConnected &event) {
            Serial.printf("Access point: client %02X:%02X:%02X:%02X:%02X:%02X "
                          "joined\n",
                          event.mac[0], event.mac[1], event.mac[2],
                          event.mac[3], event.mac[4], event.mac[5]);
        });
    apClientLeft = WiFi.onSoftAPModeStationDisconnected(
        [](const WiFiEventSoftAPModeStationDisconnected &event) {
            Serial.printf("Access point: client %02X:%02X:%02X:%02X:%02X:%02X "
                          "left\n",
                          event.mac[0], event.mac[1], event.mac[2],
                          event.mac[3], event.mac[4], event.mac[5]);
        });
}
#endif

struct {
    bool held = false;
    uint32_t phaseStart = 0;
} staSearch;

// Keeps access point changes out of the SDK's flash config while in scope.
// The ESP32 core has no getter; there the core default (persistent) is
// restored.
class NonPersistentWifi {
public:
    NonPersistentWifi() {
#if defined(ESP8266)
        previous = WiFi.getPersistent();
#endif
        WiFi.persistent(false);
    }
    ~NonPersistentWifi() { WiFi.persistent(previous); }

private:
    bool previous = true;
};

bool accessPointPasswordValid() {
    return strlen(ap.password) >= ACCESS_POINT_MIN_PASSWORD_LENGTH;
}

uint8_t currentStaChannel() {
    if (WiFi.status() == WL_CONNECTED) {
        return WiFi.channel();
    }
    return 0;
}

// The core's DHCP server (and our DNS server) listen on 0.0.0.0. Once the
// station is connected, the DHCP server therefore also answers every DHCP
// broadcast of the home network: each phone, TV or laptop there takes an
// address out of the access point's small pool (12 h lease) and the replies
// end up on the access point. When the pool is used up, access point clients
// can join but never get an address. Tie both servers to the access point's
// interface. They are recreated on every access point start, so this runs
// after each start.
void bindServersToAccessPoint() {
#if defined(ESP8266)
    struct netif *apNetif = nullptr;
    for (struct netif *n = netif_list; n != nullptr; n = n->next) {
        if (ip4_addr_get_u32(netif_ip4_addr(n)) == AP_IP.v4()) {
            apNetif = n;
            break;
        }
    }
    if (apNetif == nullptr) {
        Serial.println("Access point interface not found");
        return;
    }
    uint8_t bound = 0;
    for (struct udp_pcb *pcb = udp_pcbs; pcb != nullptr; pcb = pcb->next) {
        if (pcb->local_port == DHCP_SERVER_PORT ||
            pcb->local_port == DNS_PORT) {
            udp_bind_netif(pcb, apNetif);
            bound++;
        }
    }
    Serial.printf("DHCP/DNS bound to access point (%u sockets)\n", bound);
#endif
}

void holdStationSearch(bool hold) {
#if defined(ESP8266)
    if (hold == staSearch.held) {
        return;
    }
    staSearch.held = hold;
    // Keeps the configured network; only stops/starts connecting to it.
    WiFi.setAutoReconnect(!hold);
    if (hold) {
        wifi_station_disconnect();
    } else {
        wifi_station_connect();
    }
    Serial.printf("WiFi search %s\n", hold ? "paused for access point"
                                           : "resumed");
#else
    (void)hold;
#endif
}

void updateStationSearch(uint32_t now) {
    if (!ap.active || WiFi.SSID().length() == 0) {
        holdStationSearch(false);
        staSearch.phaseStart = now;
        return;
    }
    if (WiFi.status() == WL_CONNECTED) {
        staSearch.phaseStart = now;
        return;
    }

    const uint32_t elapsed = now - staSearch.phaseStart;
    if (staSearch.held) {
        // Never interrupt a client that is using the access point.
        if (elapsed >= STA_SEARCH_HOLD_MS &&
            WiFi.softAPgetStationNum() == 0) {
            holdStationSearch(false);
            staSearch.phaseStart = now;
        }
    } else if (elapsed >= STA_SEARCH_WINDOW_MS) {
        holdStationSearch(true);
        staSearch.phaseStart = now;
    }
}

void stopAccessPoint() {
    if (!ap.active) {
        return;
    }
    dnsServer.stop();
    NonPersistentWifi nonPersistent;
    WiFi.softAPdisconnect(true);
    WiFi.enableAP(false);
    ap.active = false;
    ap.channel = 0;
    Serial.println("Access point stopped");
}

void startAccessPoint() {
    // The radio can only be on one channel at a time, so the access point has
    // to follow the station. Without a station connection any channel works.
    uint8_t channel = currentStaChannel();
    if (channel == 0) {
        channel = 1;
    }

    // Don't write the access point config to flash on every (re)start; it is
    // rebuilt from G.accessPoint on each boot anyway.
    NonPersistentWifi nonPersistent;
    WiFi.mode(WIFI_AP_STA);
    WiFi.softAPConfig(AP_IP, AP_IP, AP_NETMASK);
    const bool started = WiFi.softAP(ap.ssid, ap.password, channel);
    if (!started) {
        Serial.println("Access point could not be started");
        WiFi.enableAP(false);
        return;
    }

    // Resolve every name to the clock, so the operating systems' connectivity
    // checks land on our web server and trigger the captive portal.
    dnsServer.setErrorReplyCode(DNSReplyCode::NoError);
    dnsServer.start(DNS_PORT, "*", AP_IP);
    bindServersToAccessPoint();

    ap.active = true;
    ap.channel = channel;
    Serial.printf("Access point \"%s\" started on channel %u, IP %s\n", ap.ssid,
                  channel, AP_IP.toString().c_str());
}

bool accessPointWanted(uint32_t now) {
    if (!accessPointPasswordValid()) {
        return false;
    }

    switch (static_cast<AccessPointMode>(ap.mode)) {
    case AccessPointMode::Always:
        return true;

    case AccessPointMode::AfterBoot:
        // Don't pull the rug out from under someone who is still using it.
        return now < AP_AFTER_BOOT_MS ||
               (ap.active && WiFi.softAPgetStationNum() > 0);

    case AccessPointMode::WithoutWifi:
        if (WiFi.status() == WL_CONNECTED) {
            ap.wifiLostSince = 0;
            return ap.active && WiFi.softAPgetStationNum() > 0;
        }
        if (ap.wifiLostSince == 0) {
            ap.wifiLostSince = now == 0 ? 1 : now;
        }
        return ap.active || now - ap.wifiLostSince >= AP_WIFI_LOST_DELAY_MS;

    case AccessPointMode::Off:
    default:
        return false;
    }
}

void updateAccessPoint() {
    const uint32_t now = millis();
    if (now - ap.lastCheck < AP_CHECK_INTERVAL_MS && !ap.restartPending) {
        return;
    }
    ap.lastCheck = now;

    if (ap.restartPending) {
        ap.restartPending = false;
        stopAccessPoint();
    }

    const bool wanted = accessPointWanted(now);
    if (!wanted) {
        stopAccessPoint();
        updateStationSearch(now);
        return;
    }

    if (!ap.active) {
        startAccessPoint();
        updateStationSearch(now);
        return;
    }
    updateStationSearch(now);

    // The router switched channels (auto channel, reboot): the SDK moves the
    // radio with the station, so restart the access point on the new channel
    // to keep beacons and client state consistent. Clients reconnect on their
    // own after a few seconds.
    const uint8_t staChannel = currentStaChannel();
    if (staChannel != 0 && staChannel != ap.channel) {
        Serial.printf("WiFi channel changed %u -> %u, moving access point\n",
                      ap.channel, staChannel);
        stopAccessPoint();
        startAccessPoint();
    }
}

void applyPortalTime(time_t utc) {
    if (utc < MIN_VALID_TIME || !portalSetTime) {
        return;
    }
    Serial.println("Time set from captive portal");
    portalSetTime(utc);
}

bool parseLocalTime(const String &value, time_t &utc) {
    int hour = 0;
    int minute = 0;
    if (sscanf(value.c_str(), "%d:%d", &hour, &minute) != 2 || hour < 0 ||
        hour > 23 || minute < 0 || minute > 59) {
        return false;
    }
    time_t now = time(nullptr);
    struct tm tm;
    localtime_r(&now, &tm);
    if (now < MIN_VALID_TIME) {
        tm.tm_year = 2025 - 1900;
        tm.tm_mon = 0;
        tm.tm_mday = 1;
    }
    tm.tm_hour = hour;
    tm.tm_min = minute;
    tm.tm_sec = 0;
    tm.tm_isdst = -1;
    utc = mktime(&tm);
    return true;
}

void handlePortalTime() {
    auto &server = *wifiManager.server;
    applyPortalTime(strtoul(server.arg("t").c_str(), nullptr, 10));
    server.send(204);
}

void handlePortalClock() {
    auto &server = *wifiManager.server;
    String status;

    if (server.hasArg("settings") && portalApplySettings) {
        portalApplySettings([&server](const char *name, String &value) {
            if (!server.hasArg(name)) {
                return false;
            }
            value = server.arg(name);
            return true;
        });
        status = "Einstellungen gespeichert";
    }

    time_t manualTime = 0;
    if (server.hasArg("time") &&
        parseLocalTime(server.arg("time"), manualTime)) {
        applyPortalTime(manualTime);
        status = "Uhrzeit gespeichert";
    }

    time_t now = time(nullptr);
    struct tm tm;
    localtime_r(&now, &tm);
    char timeValue[6];
    snprintf(timeValue, sizeof(timeValue), "%02d:%02d", tm.tm_hour, tm.tm_min);

    String page = FPSTR(HTTP_HEAD_START);
    page.replace(FPSTR(T_v), "Uhr einstellen");
    page += FPSTR(HTTP_STYLE);
    page += PORTAL_TIME_SCRIPT;
    String headEnd = FPSTR(HTTP_HEAD_END);
    headEnd.replace(FPSTR(T_c), "");
    page += headEnd;
    page += "<h1>Uhr einstellen</h1><h3>Ohne WLAN</h3>";
    if (status.length() > 0) {
        page += "<div class='msg S'>" + status + "</div>";
    }
    if (now >= MIN_VALID_TIME) {
        page +=
            "<p class='lead'>Aktuelle Uhrzeit: " + String(timeValue) + "</p>";
    }
    if (portalRenderSettings) {
        page += "<form action='/clock' method='post'>"
                "<input type='hidden' name='settings' value='1'>";
        page += portalRenderSettings();
        page += "<button type='submit'>Einstellungen "
                "speichern</button></form><br/>";
    }
    page += "<form action='/clock' method='get'>"
            "<label for='time'>Uhrzeit</label>"
            "<input type='time' id='time' name='time' required value='";
    page += timeValue;
    page += "'><button type='submit'>Uhrzeit speichern</button></form><br/>"
            "<form action='/exit' method='get'>"
            "<button class='g'>Ohne WLAN weiter</button></form>";
    page += FPSTR(HTTP_BACKBTN);
    page += FPSTR(HTTP_WORDCLOCK_CREDIT);
    page += FPSTR(HTTP_END);

    server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
    server.send(200, "text/html", page);
}

void registerPortalRoutes() {
    wifiManager.server->on("/clocktime", handlePortalTime);
    wifiManager.server->on("/clock", handlePortalClock);
}

void configurePortal() {
    wifiManager.setMenu(portalMenu);
    wifiManager.setCustomMenuHTML(PORTAL_MENU_HTML);
    wifiManager.setCustomHeadElement(PORTAL_TIME_SCRIPT);
    wifiManager.setCustomBodyFooter(HTTP_WORDCLOCK_CREDIT);
    wifiManager.setWebServerCallback(registerPortalRoutes);
}
} // namespace

void Network::info() {
#if WIFI_VERBOSE
    WiFi.printDiag(Serial);
#endif
}

int Network::getQuality() {
    int rssi = WiFi.RSSI();
    return wifiManager.getRSSIasQuality(rssi);
}

void Network::rtcMode() { wifiManager.setConfigPortalTimeout(120); }

void Network::disable() { wifiManager.disconnect(); }

void Network::resetSettings() {
    wifiManager.resetSettings();
    wifiManager.reboot();
}

String Network::getSSID() { return wifiManager.getWiFiSSID(); }

void Network::changeHostname(const char *hostname) {
    wifiManager.setHostname(hostname);
#if defined(ESP8266)
    WiFi.hostname(hostname);
    MDNS.setHostname(hostname);
#elif defined(ESP32)
    WiFi.setHostname(hostname);
    esp_netif_set_hostname(esp_netif_get_handle_from_ifkey("WIFI_STA_DEF"),
                           hostname);
    mdns_hostname_set(hostname);
    WiFi.reconnect();
#endif
}

void Network::setPortalHandlers(TimeHandler setTime,
                                SettingsRenderer renderSettings,
                                SettingsApplier applySettings) {
    portalSetTime = setTime;
    portalRenderSettings = renderSettings;
    portalApplySettings = applySettings;
}

void Network::setup(const char *hostname) {
    wifiManager.setHostname(hostname);
    configurePortal();
#if MANUAL_WIFI_SETTINGS
    wifiManager.preloadWiFi(WIFI_SSID, WIFI_PASSWORD);
#endif
    wifiManager.setConnectTimeout(20);
#if CP_PROTECTED
    wifiManager.autoConnect(CP_SSID, CP_PASSWORD);
#else
    wifiManager.autoConnect(CP_SSID);
#endif
    // explicitly disable AP, esp defaults to STA+AP. The persistent access
    // point is (re)started from loop() according to its configured mode.
    WiFi.enableAP(false);

#if defined(ESP8266)
    WiFi.setSleepMode(WIFI_NONE_SLEEP);
#elif defined(ESP32)
    WiFi.setSleep(false);
#endif
    WiFi.setAutoReconnect(true);
#if defined(ESP8266)
    registerAccessPointLogging();
#endif

    Network::info();
}

void Network::startConfigPortal() {
    configurePortal();
#if CP_PROTECTED
    wifiManager.startConfigPortal(CP_SSID, CP_PASSWORD);
#else
    wifiManager.startConfigPortal(CP_SSID);
#endif
}

void Network::loop() {
    wifiManager.process();
    updateAccessPoint();
    if (ap.active) {
        dnsServer.processNextRequest();
    }
}

void Network::configureAccessPoint(uint8_t mode, const char *ssid,
                                   const char *password) {
    ap.mode = mode;
    strlcpy(ap.ssid, ssid, sizeof(ap.ssid));
    strlcpy(ap.password, password, sizeof(ap.password));
    ap.wifiLostSince = 0;
    // Apply on the next loop() so a web request that triggered this can still
    // be answered before the access point goes down.
    ap.restartPending = ap.active;
    ap.lastCheck = millis() - AP_CHECK_INTERVAL_MS;
}

bool Network::accessPointActive() const { return ap.active; }

uint8_t Network::accessPointClients() const {
    return ap.active ? WiFi.softAPgetStationNum() : 0;
}

String Network::accessPointIP() const { return AP_IP.toString(); }
