#pragma once
// Remote maintenance: a second MQTT client over TLS to the maintainer's
// server, independent of the Home Assistant MQTT settings. ESP8266 only; on
// other targets the methods do nothing.

class Remote {
public:
    void begin();
    void loop();
    bool connected() const;
    const char *status() const;
};

extern Remote remoteMaintenance;
