🇬🇧 English | [🇩🇪 Deutsch](README.md)

# WordClock

<a href="https://wiki.noahprojects.de"><picture>
  <source media="(prefers-color-scheme: dark)" srcset="pics/noahprojects-logo-dark.png">
  <img src="pics/noahprojects-logo-light.png" alt="noahprojects" height="40">
</picture></a>

**WordClock by noahprojects**

<img src="pics/wordclock-webpage-light.png" alt="Web interface in light mode, desktop on the left, phone on the right"/>
<img src="pics/wordclock-webpage-dark.png" alt="Web interface in dark mode, desktop on the left, phone on the right"/>

Firmware for a word clock with a Wemos D1 Mini and a WS2812B LED strip. The default is an 11 × 11 front without separate minute LEDs (121 LEDs, LED 0 bottom left, rows in a serpentine), data pin GPIO2 (D4).

## Features

- **Web interface** plain and clear, with a live preview of the front, light and dark mode (follows the system, sun/moon toggle), in seven languages
- **Own access point** `Wordclock` next to the home WiFi: always on, 10 minutes after power-up, only without home WiFi, or off. Connecting opens the web interface directly
- **Colours:** colour wheel with brightness, colour temperature and favourites. Colour modes single colour, "Polychrome" (gradient from a primary to a secondary colour) and "Random per word". RGB and RGBW LEDs
- **Modes:** word clock, digital clock, scrolling text, symbols, colour, rainbow, fire, seconds and seconds frame
- **Transitions** between minutes, e.g. roll, fade, laser, matrix rain or fireworks
- **Brightness** by time of day, in eight time slots
- **WiFi setup:** on first start the clock opens the WiFi `WordClock-Setup` with a setup page in the style of the web interface
- **Offline setup:** the setup portal sets the time (from your phone), colour, front layout and build type without any home network, an RTC keeps the time through power cuts
- **15 languages and dialects** with more than 30 front layouts
- **Home Assistant** via MQTT with auto-discovery
- **Updates** via the flash page or the web interface

<p align="center">
<img src="pics/ModeWordclock.png" alt="Wordclock" width="300"/> <img src="pics/ModeDigitalClock.gif" alt="DigitalClock" width="300"/>
<img src="pics/ModeColors.gif" alt="Colors" width="300"/> <img src="pics/ModeRainbow.gif" alt="Rainbow" width="300"/>
<img src="pics/ModeSymbol.gif" alt="Symbol" width="300"/> <img src="pics/ModeSeconds.gif" alt="Seconds" width="300"/>
<img src="pics/ModeScrollingText.gif" alt="ScrollingText" width="300"/> <img src="pics/Animation.gif" alt="Animation" width="300"/>
<img src="pics/SecondsInFrame.gif" alt="FrameSeconds" width="300"/>
</p>

## Installation

The firmware is installed straight from the browser on the **[flash page](https://noahprojectsde.github.io/wordclock-flasher/)**, no software needed:

1. Connect the Wemos D1 Mini with a USB data cable.
2. Open the [flash page](https://noahprojectsde.github.io/wordclock-flasher/) in Chrome or Edge and choose **Neu installieren** (fresh install).
3. For later updates choose **Update** there, all settings are kept.

## WiFi setup

<img src="pics/wordclock-setup-portal-light.png" alt="WiFi setup on a phone: start page, WiFi selection and setting the clock without WiFi"/>

1. Connect to the WiFi `WordClock-Setup`, the setup page opens automatically.
2. Choose **WLAN einrichten** (set up WiFi) and enter your home WiFi. Or use **Uhr ohne WLAN einstellen** (set up without WiFi) to set time, colour and front directly.
3. The web interface is then at http://wordclock.local or the IP address shown.
4. The clock also has its own WiFi `Wordclock` (password `word1234clock!`, changeable under *Settings → Own access point*), then at http://4.3.2.1.

## Documentation

The detailed pages are in German:

- [Installation](docs/Installation.md), [Einrichtung (setup)](docs/Einrichtung.md), [Weboberfläche (web interface)](docs/Weboberflaeche.md), [Hardware](docs/Hardware.md), [Smart Home](docs/SmartHome.md), [Fehlersuche (troubleshooting)](docs/Fehlersuche.md)
- [Manual (PDF)](docs/Anleitung.pdf) and [changelog](CHANGELOG.md)

## Credits and license

This project is based on [Multilayout-ESP-Wordclock](https://github.com/ESPWortuhr/Multilayout-ESP-Wordclock) by ESPWortuhr and all contributors. The web interface, the WiFi setup, the access point and the defaults were reworked for this version.

BSD-3: the software may be used, modified and redistributed freely as long as the copyright notice is kept. Details in [LICENSE](LICENSE).

---

WordClock by noahprojects · [wiki.noahprojects.de](https://wiki.noahprojects.de)
