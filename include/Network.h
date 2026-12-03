#pragma once

#include <Arduino.h> // String
#include <functional>
#include <time.h>

class Network {
public:
    using TimeHandler = std::function<void(time_t)>;
    using ArgLookup = std::function<bool(const char *, String &)>;
    using SettingsRenderer = std::function<String()>;
    using SettingsApplier = std::function<void(const ArgLookup &)>;

    Network(/* args */) = default;
    ~Network() = default;

    void info();
    int getQuality();
    void disable();
    void resetSettings();
    String getSSID();
    void rtcMode();
    void changeHostname(const char *hostname);
    void setPortalHandlers(TimeHandler setTime, SettingsRenderer renderSettings,
                           SettingsApplier applySettings);

    void setup(const char *hostname);
    void startConfigPortal();
    void loop();

    /*
     * Persistent access point next to the station connection. mode is an
     * AccessPointMode value; the access point only starts with a WPA2
     * password of at least 8 characters. Calling this again (e.g. after the
     * password or the hostname changed) restarts a running access point.
     */
    void configureAccessPoint(uint8_t mode, const char *ssid,
                              const char *password);
    bool accessPointActive() const;
    uint8_t accessPointClients() const;
    String accessPointIP() const;
};
