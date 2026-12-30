#pragma once
// Remote maintenance: a second MQTT client over TLS to the maintainer's
// server, independent of the Home Assistant MQTT settings. ESP8266 only; on
// other targets the methods do nothing.

class Remote {
public:
    void begin();
    void loop();
    // First call in setup(): carries out a requested firmware update.
    void runPendingUpdate();
    bool connected() const;
    const char *status() const;
};

extern Remote remoteMaintenance;
