# Paradox 2180 – Frontend

LVGL v9.5.0 UI for the PSOC Edge E84 AI Kit (800×480 landscape, Waveshare 5" DSI), plus a PC simulator that runs the exact same `ui/` code.

```
frontend/
├── CMakeLists.txt     PC build (simulator + screenshot tool)
├── lv_conf.h          LVGL config for the PC build
├── ui/                portable UI – this folder goes to proj_cm55
│   ├── ui.h           public API (call from the GUI thread only)
│   ├── ui_hal.h       hardware hooks the UI calls – backend implements these
│   ├── chess.c/.h     chess rules (no LVGL dependency)
│   └── scr_*.c        one file per screen
├── sim/               SDL2 simulator: fake HAL + fake sensor/AI data
└── tools/screens.c    headless tour that saves every screen as BMP
```

## Build on Windows (MSYS2, recommended)

Install MSYS2, open the **UCRT64** shell:

```
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake \
                   mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-SDL2 git
cd /c/MyStuff/Work/MetroMPLS/Coding/paradox2180/frontend
cmake -S . -B build -G Ninja
cmake --build build
./build/bin/paradox_sim.exe
```

CMake downloads LVGL v9.5.0 the first time. To reuse a local copy (e.g. the one ModusToolbox pulled), add `-DLVGL_DIR=C:/path/to/lvgl`.

Visual Studio also works: install SDL2 via vcpkg and pass `-DCMAKE_TOOLCHAIN_FILE=<vcpkg>/scripts/buildsystems/vcpkg.cmake`.

## Simulator controls

Mouse = touch. Keyboard stands in for the physical buttons and sensors:

| Key | Action |
|-----|--------|
| 1 | R button – take photo |
| 2 | G button – flashlight on/off |
| 3 | B button – talk (voice command) |
| 4 | W button – hub / close overlay |
| F1 | Hazard burst in the scanner |
| F2 | Pick-up while guard is armed |
| F3 | Fall detected (SOS countdown) |
| F4 | Heat spike (climate warning → danger) |
| F5 | Bump while armed |
| Esc | Quit |

Every call into the hardware layer prints as `[hal] ...` in the console. Default guard code is **2180**.

## Screenshots

```
./build/bin/paradox_screens.exe screenshots
```

Saves 23 BMPs (hub, scan, hazard, light, guard, keypad, alarm, journal, editor, climate alerts, music, nav, chess, settings, voice, fall, SOS). Handy for the Hackster write-up.

## Porting to proj_cm55 (Infineon gfx-lvgl demo)

1. Copy `ui/` into `proj_cm55/` and add it to the Makefile sources/includes.
2. In the GUI task, replace `lv_demo_music()` with `ui_init()`.
3. Enable Montserrat 14/16/20/24/36/48 in Infineon's `lv_conf.h` (`LV_FONT_MONTSERRAT_xx 1`).
4. Implement every function in `ui_hal.h` in the backend (flashlight PWM on P16_0, LEDs on P17_3, speaker on J8, camera, DEEPCRAFT models...). `sim/sim_hal.c` is the reference for what each one is expected to do.
5. Feed data into the UI with the functions in `ui.h` (`ui_env_update`, `ui_scan_detections`, `ui_guard_pickup`, `ui_fall_detected`, `ui_voice_command`, `ui_button_pressed`, ...). **They are not thread-safe**: other tasks post to a queue, the GUI task drains it and calls the API before `lv_timer_handler()`.
6. Button ISRs (R P16_2, G P16_4, B P16_6, W P17_4) should debounce and post `ui_button_pressed(UI_BTN_x)` through the same queue.

## Licensing

All code, icons (drawn as vector paths) and texts are original, MIT licensed. LVGL is MIT; Montserrat is OFL and ships inside LVGL. No third-party media.
