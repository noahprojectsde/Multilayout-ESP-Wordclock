#pragma once

#include <stdint.h>

/*
 * Persistent access point next to the station connection, see
 * Network::configureAccessPoint() and the AP_* defaults in Config.h.
 */
enum class AccessPointMode : uint8_t {
    Off = 0,
    Always = 1,
    AfterBoot = 2,
    WithoutWifi = 3,
};

inline bool accessPointModeIsValid(uint32_t mode) {
    return mode <= static_cast<uint32_t>(AccessPointMode::WithoutWifi);
}

// Marks AccessPointSettings as initialised. The struct was appended to GLOBAL
// after the EEPROM layout was established, so older firmware leaves arbitrary
// bytes here and the settings have to be validated on every boot.
constexpr uint16_t ACCESS_POINT_SETTINGS_MAGIC = 0xA9C3;
constexpr uint8_t ACCESS_POINT_MIN_PASSWORD_LENGTH = 8;
