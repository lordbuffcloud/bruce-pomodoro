# bruce-pomodoro

gold on black. sting once.

A Pomodoro timer app for the [Bruce](https://github.com/pr3y/Bruce) firmware on the LilyGo T-Embed CC1101 (and other Bruce-supported boards with a display, encoder, and optional WS2812 LED ring).

Ships in two flavors:

- **Native C++ module** for users who build Bruce themselves — drop two files in, register one menu entry, rebuild, flash.
- **Userspace BJS script** for users who don't want to rebuild — load a single `.js` from SD or LittleFS and run it from Bruce's Scripts menu. Requires nothing but stock Bruce firmware.

## Features

- 25 / 5 / 15 minute Work / Short break / Long break (configurable per session).
- Round counter — every Nth pomodoro triggers a long break (default N=4).
- Sound on/off toggle.
- LED ring sin-wave breathing in red (work) / green (short break) / cyan (long break).
- Distinct audio fanfares: rising chirp ending work, falling chirp ending break, longer triumphant fanfare entering the long break.
- 3-note startup chime.
- Round-progress dots at the bottom of the run screen showing where you are in the cycle to the long break.
- Pause/resume (encoder press), skip phase (rotate forward), exit (side button).

## Install — C++ module (rebuild required)

1. `git clone https://github.com/pr3y/Bruce.git && cd Bruce`
2. Copy `src/modules/others/pomodoro.{h,cpp}` from this repo into `Bruce/src/modules/others/`.
3. In `Bruce/src/core/menu_items/ClockMenu.cpp`:

   ```cpp
   #include "modules/others/pomodoro.h"  // add near the timer include

   // then inside showSubMenu(), next to Timer:
   {"Pomodoro", [=]() { Pomodoro(); }},
   ```

4. Build: `pio run -e <your-board-env>` (e.g. `lilygo-t-embed-cc1101`).
5. Flash: `pio run -e <env> -t upload`.
6. On device: **Main Menu → Clock → press encoder → Pomodoro**.

## Install — BJS script (no rebuild)

1. Copy `sd_files/interpreter/pomodoro_t-embed.js` to your device:
   - **SD card**: `scripts/`, `BruceScripts/`, or `BruceJS/` on the SD root.
   - **LittleFS via WiFi**: Bruce → Files → WebUI → upload to `scripts/`.
2. On device: **Main Menu → Scripts → pomodoro_t-embed** → press encoder.

## Controls

| Control | Setup screen | Running |
|---|---|---|
| Rotate encoder | Change value | (Forward = skip phase) |
| Encoder press | Next field / Start | Pause / Resume |
| Side button | Back to Clock | Exit session |

## License

AGPL-3.0, matching upstream Bruce. See [LICENSE](./LICENSE).

## Tested on

- LilyGo T-Embed CC1101 (ESP32-S3, 16MB flash, 8MB PSRAM)
- Bruce firmware ~Nov 2025-Jan 2026

Should work unchanged on other Bruce builds with a display, encoder, and (optionally) WS2812 LED ring. The LED code is gated by `#ifdef HAS_RGB_LED`.
