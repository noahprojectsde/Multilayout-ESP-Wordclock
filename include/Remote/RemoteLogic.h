#pragma once
// Pure helpers for remote maintenance: no networking, host-tested in
// test/test_remote_logic.cpp. Payloads mirror what the web interface sends
// over the WebSocket, so the existing command handling applies them.

#include "WordClockState.h"
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

namespace remote {

constexpr uint16_t REMOTE_SETTINGS_MAGIC = 0x5EC1;
// 96 bit; G has 35 bytes left before the power cycle counter.
constexpr size_t PASSWORD_LENGTH = 24;

inline void deviceId(uint32_t chipId, char (&out)[12]) {
    snprintf(out, sizeof(out), "wc-%06lx",
             static_cast<unsigned long>(chipId & 0xffffffffu));
}

inline void makePassword(uint32_t (*rng)(), char (&out)[PASSWORD_LENGTH + 1]) {
    static const char digits[] = "0123456789abcdef";
    for (size_t i = 0; i < PASSWORD_LENGTH; i += 8) {
        uint32_t r = rng();
        for (size_t j = 0; j < 8; j++, r >>= 4) {
            out[i + j] = digits[r & 0xf];
        }
    }
    out[PASSWORD_LENGTH] = '\0';
}

inline bool passwordValid(const char *pw, size_t size) {
    if (size <= PASSWORD_LENGTH || strnlen(pw, size) != PASSWORD_LENGTH) {
        return false;
    }
    return strspn(pw, "0123456789abcdef") == PASSWORD_LENGTH;
}

inline int hexDigit(char c) {
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    return -1;
}

inline bool hexToHsb(const char *hex, HsbColor &out) {
    if (!hex || hex[0] != '#' || strlen(hex) != 7) {
        return false;
    }
    uint8_t rgb[3];
    for (int i = 0; i < 3; i++) {
        const int hi = hexDigit(hex[1 + 2 * i]);
        const int lo = hexDigit(hex[2 + 2 * i]);
        if (hi < 0 || lo < 0) {
            return false;
        }
        rgb[i] = hi * 16 + lo;
    }
    out = HsbColor(RgbColor(rgb[0], rgb[1], rgb[2]));
    return true;
}

// Own HSV->RGB with rounding: NeoPixelBus truncates, which would drift the
// colour reported back to the dashboard by one step.
inline void hsbToHex(const HsbColor &c, char (&out)[8]) {
    float h = c.H - floorf(c.H);
    h *= 6.f;
    const int sector = static_cast<int>(h) % 6;
    const float f = h - floorf(h);
    const float v = c.B, p = v * (1.f - c.S), q = v * (1.f - c.S * f),
                t = v * (1.f - c.S * (1.f - f));
    float r, g, b;
    switch (sector) {
    case 0:
        r = v, g = t, b = p;
        break;
    case 1:
        r = q, g = v, b = p;
        break;
    case 2:
        r = p, g = v, b = t;
        break;
    case 3:
        r = p, g = q, b = v;
        break;
    case 4:
        r = t, g = p, b = v;
        break;
    default:
        r = v, g = p, b = q;
        break;
    }
    snprintf(out, sizeof(out), "#%02x%02x%02x",
             static_cast<unsigned>(lroundf(r * 255.f)),
             static_cast<unsigned>(lroundf(g * 255.f)),
             static_cast<unsigned>(lroundf(b * 255.f)));
}

inline size_t colorPayload(uint8_t command, const HsbColor &c,
                           uint8_t effectBri, uint8_t effectSpeed,
                           char (&out)[22]) {
    return snprintf(out, sizeof(out), "%03u000%03ld%03ld%03ld%03u%03u", command,
                    lroundf(c.H * 360.f), lroundf(c.S * 100.f),
                    lroundf(c.B * 100.f), effectBri, effectSpeed);
}

inline size_t brightnessPayload(const uint8_t (&h)[8], uint8_t effectBri,
                                char (&out)[34]) {
    return snprintf(out, sizeof(out),
                    "%03u%03u%03u%03u%03u%03u%03u%03u%03u%03u001",
                    COMMAND_SET_BRIGHTNESS, h[0], h[1], h[2], h[3], h[4], h[5],
                    h[6], h[7], effectBri);
}

inline size_t accessPointPayload(uint8_t mode, char (&out)[10]) {
    return snprintf(out, sizeof(out), "%03u%03u000", COMMAND_SET_ACCESS_POINT,
                    mode);
}

static const char *const AP_MODE_NAMES[] = {"off", "always", "afterboot",
                                            "nowifi"};

inline int apModeFromName(const char *name) {
    for (int i = 0; i < 4; i++) {
        if (name && strcmp(name, AP_MODE_NAMES[i]) == 0) {
            return i;
        }
    }
    return -1;
}

inline const char *apModeName(uint8_t mode) {
    return mode < 4 ? AP_MODE_NAMES[mode] : "unknown";
}

enum class Cmd { Unknown, Wink, Reboot, Set, Ota };

inline Cmd parseCmd(const char *name) {
    if (!name)
        return Cmd::Unknown;
    if (strcmp(name, "wink") == 0)
        return Cmd::Wink;
    if (strcmp(name, "reboot") == 0)
        return Cmd::Reboot;
    if (strcmp(name, "set") == 0)
        return Cmd::Set;
    if (strcmp(name, "ota") == 0)
        return Cmd::Ota;
    return Cmd::Unknown;
}

inline uint32_t backoffMs(uint8_t failures) {
    constexpr uint32_t start = 15000, cap = 600000;
    return failures >= 6 ? cap
                         : (start << failures < cap ? start << failures : cap);
}

} // namespace remote
