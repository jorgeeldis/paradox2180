# Paradox 2180

**A Pocket AI Companion for PSOC™ Edge City**

Paradox 2180 is a handheld Edge-AI companion built on the Infineon PSOC™ Edge E84 AI Kit. It detects hazards with its camera, listens for voice commands, protects itself with an anti-theft mode, detects falls and calls for help. Every AI model runs on the device, with no cloud needed.

Entry for the Hackster.io **PSOC™ Edge City Boss Battle**. Full build guide: [Hackster project page](#) <!-- add link -->

---

## Features

**Edge AI (DEEPCRAFT™ models)**
- **Hazard detection:** the camera detects trash, contaminants and hazards (Cortex-M55 + Ethos-U55 NPU)
- **Voice commands:** a wake word and short commands (Cortex-M33 + NNLite)
- **Anti-theft mode:** the IMU tells a pick-up apart from a bump and sounds the alarm if the code isn't entered
- **Fall detection + SOS:** flashes SOS in Morse on the flashlight and alerts your phone

**Other features**
- Journal (text and voice notes), environmental alerts (temperature, humidity, pressure), sync with phone/PC over Wi-Fi or Bluetooth, music player, breadcrumb navigation, chess

---

## Repository structure

```
paradox2180/
├── backend/     # ModusToolbox™ application: firmware, sensors, AI models, state machine
├── frontend/    # LVGL user interface + PC simulator
├── LICENSE
└── README.md
```

---

## Hardware

| Component | Qty |
|---|---|
| Infineon PSOC™ Edge E84 AI Kit (KIT_PSE84_AI) + OV7675 camera | 1 |
| Waveshare 5" MIPI-DSI capacitive touchscreen (800×480) | 1 |
| 3.7 V 2000 mAh LiPo + TP4056 USB-C charger (with protection) | 1 |
| 5 V boost converter + 3 A power switch | 1 |
| 3 W white LED + constant-current driver with PWM input | 1 |
| PL9823 5 mm addressable RGB LEDs + WS2812 camera ring | 4 + 1 |
| Illuminated momentary push buttons (R, G, B, W) | 4 |
| 3 W 8 Ω speaker | 1 |

The full bill of materials with links is on the Hackster page.

### Pin map (expansion header, 3.3 V I/O)

| Function | Port | Arduino | Header pin |
|---|---|---|---|
| Flashlight PWM | P16_0 | D3 | 6 |
| Button R | P16_2 | D5 | 8 |
| Button G | P16_4 | D7 | 10 |
| Button B | P16_6 | D9 | 12 |
| Button W | P17_4 | D11 | 14 |
| LED data | P17_3 | D13 | 16 |
| GND | — | — | 20 |

Other connections: battery to **J3**, speaker to **J8**, screen to **J10** (MIPI-DSI), camera to **J2** (USB-C). Programming and debugging go through **J1** (KitProg3).

---

## Getting started

### Requirements
- [ModusToolbox™](https://www.infineon.com/cms/en/design-support/tools/sdk/modustoolbox-software/) 3.8 or later
- [DEEPCRAFT™ Studio](https://developer.imagimob.com/install-download-studio)
- VS Code (or Eclipse for ModusToolbox™)
- For the frontend simulator: CMake, SDL2 and a C compiler

### Backend (firmware)
```bash
git clone https://github.com/jorgeeldis/paradox2180.git
cd paradox2180/backend
make getlibs      # download the libraries
make program      # build all cores and flash the board through J1
```
Open a serial terminal on the KitProg3 COM port at **115200 8N1** to see the log.

> Copy `config.example.h` to `config.h` and set your Wi-Fi credentials and anti-theft code before building. `config.h` is ignored by git.

### Frontend (LVGL simulator)
```bash
cd paradox2180/frontend
cmake -B build
cmake --build build
./build/bin/main   # opens an 800×480 window that acts as the screen
```
The same UI code in `frontend/ui/` is used by the firmware on the board.

### AI models
The models were trained in DEEPCRAFT™ Studio and exported as C code (`model.c` / `model.h`) into the backend. See the Hackster page for the data collection and training steps.

---

## License

This project is released under the [MIT License](LICENSE).

### Third-party software
- [LVGL](https://github.com/lvgl/lvgl): MIT License
- Infineon ModusToolbox™ libraries and code examples: see each library's own license file
- AI models created with Infineon DEEPCRAFT™ Studio
