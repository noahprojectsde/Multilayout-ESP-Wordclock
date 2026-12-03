# Tools

## ClockType simulator

`clock_type_simulator.py` renders the front matrix definitions from
`include/WordClockTypes/*.hpp`. It parses the layout comment and the
`show(FrontWord)` coordinate mappings, so it is useful for checking ClockType
edits without flashing hardware.

Examples:

```sh
python3 tools/clock_type_simulator.py --list
python3 tools/clock_type_simulator.py DE16x18 --word day_noon --active-letters --show-inactive
python3 tools/clock_type_simulator.py DE16x18 --time 12:00 --active-letters
python3 tools/clock_type_simulator.py DE10x11 --time 22:45 --use-45
python3 tools/clock_type_simulator.py EN10x11 --available-words
```

The simulator warns about words that a layout does not map, matching the
firmware behavior where unknown `FrontWord` values simply do not light pixels.

## ClockType GUI

`clock_type_gui.py` starts a local web GUI around the simulator.

```sh
python3 tools/clock_type_gui.py
```

Then open `http://127.0.0.1:8765/`.

## Web interface screenshots

`capture_web_screenshots.mjs` renders the README images
(`pics/wordclock-webpage-{light,dark}.png`) and the manual images
(`docs/Logos/WebFrontend*.png`) from the built web page. A mocked WebSocket
answers like a clock with the default configuration, and the time is frozen at
20:25, so the images only change when the UI does.

```sh
rm -rf /tmp/wp && PIO_WEBPAGE_TEMP=/tmp/wp PIO_WEBPAGE_TARGET=/tmp/wp.inc \
  PIO_ENV_NAME=ESP8266 npx grunt build
node tools/capture_web_screenshots.mjs /tmp/wp
```

Needs Playwright with Chromium (`npm i -g playwright && npx playwright install chromium`).
