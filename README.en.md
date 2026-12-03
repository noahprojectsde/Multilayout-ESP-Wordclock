🇬🇧 English | [🇩🇪 Deutsch](README.md)

# WordClock

**WordClock by noahprojects**

<img src="pics/wordclock-webpage-light.png" alt="Web interface in light mode, desktop on the left, phone on the right"/>
<img src="pics/wordclock-webpage-dark.png" alt="Web interface in dark mode, desktop on the left, phone on the right"/>

Firmware for a word clock with an ESP8266, ESP32 or ESP32-C3 and an LED strip (WS2812 or SK6812). The default is an 11 × 11 front without separate minute LEDs (121 LEDs, LED 0 bottom left, rows in a serpentine) on a Wemos D1 Mini, data pin GPIO2 (D4).

## Features

- **Web interface** plain and clear, with a live preview of the front, light and dark mode (follows the system, sun/moon toggle), in seven languages
- **Own access point** `Wordclock` next to the home WiFi: always on, 10 minutes after power-up, only without home WiFi, or off. Connecting opens the web interface directly
- **Colours:** colour wheel with brightness, colour temperature and favourites. Colour modes single colour, "Polychrome" (gradient from a primary to a secondary colour) and "Random per word". RGB and RGBW LEDs
- **Modes:** word clock, digital clock, scrolling text, symbols, colour, rainbow, fire, seconds and seconds frame
- **Transitions** between minutes, e.g. roll, fade, laser, matrix rain or fireworks
- **Brightness** by time of day, in eight time slots
- **Offline setup:** the setup portal sets the time (from your phone), colour, front layout and build type without any home network, an RTC keeps the time through power cuts
- **15 languages and dialects** with more than 30 front layouts
- **Home Assistant** via MQTT with auto-discovery
- **Updates** through the web interface without a cable

<p align="center">
<img src="pics/ModeWordclock.png" alt="Wordclock" width="300"/> <img src="pics/ModeDigitalClock.gif" alt="DigitalClock" width="300"/>
<img src="pics/ModeColors.gif" alt="Colors" width="300"/> <img src="pics/ModeRainbow.gif" alt="Rainbow" width="300"/>
<img src="pics/ModeSymbol.gif" alt="Symbol" width="300"/> <img src="pics/ModeSeconds.gif" alt="Seconds" width="300"/>
<img src="pics/ModeScrollingText.gif" alt="ScrollingText" width="300"/> <img src="pics/Animation.gif" alt="Animation" width="300"/>
<img src="pics/SecondsInFrame.gif" alt="FrameSeconds" width="300"/>
</p>

## Installation

The easiest way is the **[web installer](https://noahprojectsde.github.io/wordclock-flasher/)**: connect the Wemos D1 Mini via USB, open it in Chrome or Edge, install. The firmware comes from the latest [release](https://github.com/noahprojectsde/Multilayout-ESP-Wordclock/releases).

Build it yourself with PlatformIO:

```sh
git clone https://github.com/noahprojectsde/Multilayout-ESP-Wordclock
cd Multilayout-ESP-Wordclock
pio run -e ESP8266 -t upload
```

## Setup

1. Connect to the WiFi network `WordClock-Setup` and enter your home WiFi in the portal, or set time, colour and front there without WiFi.
2. Open the web interface at http://wordclock.local or the IP address the clock shows.
3. The clock is also reachable through its own WiFi `Wordclock` (password `word1234clock!`, change it under *Settings → Own access point*), then at http://4.3.2.1.

## Documentation

- **[Manual (PDF, German)](docs/Anleitung.pdf):** installation, hardware, pins, web interface, troubleshooting
- **[Changelog](CHANGELOG.md):** changes per version
- **[Wiki of the original project](https://github.com/ESPWortuhr/Multilayout-ESP-Wordclock/wiki/English):** all front layouts, configuration and MQTT in detail

## Credits and license

This project is based on [Multilayout-ESP-Wordclock](https://github.com/ESPWortuhr/Multilayout-ESP-Wordclock) by ESPWortuhr and all contributors. The web interface, the access point and the defaults were reworked for this version.

BSD-3: the software may be used, modified and redistributed freely as long as the copyright notice is kept. Details in [LICENSE](LICENSE).

---

WordClock by noahprojects · [noahprojects.de](https://noahprojects.de)
