# Paradox 2180

**A pocket AI companion for PSOC Edge City**

Paradox 2180 is a handheld device built on the Infineon PSOC Edge E84 AI Kit. It listens for voice commands, lights your way, lets you mark a hazard on a picture and send it to your phone, guards itself, and calls for help if you fall. The AI runs on the device, with no cloud.

Made for the Hackster.io **PSOC Edge City Boss Battle**. <!-- Add the Hackster link here -->

![Paradox 2180 case, with parts that glow in the dark](docs/images/glow-in-the-dark.png)

## Features

**AI on the device** (models trained in DEEPCRAFT Studio)

| Feature | How it works | Runs on |
| --- | --- | --- |
| Voice commands | Say "Paradox", then: flashlight on, take a picture, scan, lock device, music, weather or SOS | Cortex-M55 |
| Anti-theft | Tells a pick-up from a bump. Without the code, the alarm goes off | Ethos-U55 NPU |
| Fall detection | The model and a real impact (2.2 g or more) must agree. If you don't answer in 10 seconds, it flashes SOS and alerts your phone | Cortex-M55 |

**Everything else**

- Live camera view: take a picture, draw squares, circles and arrows, and send it to your phone over Bluetooth
- LED ring that shows alerts and works as a flashlight
- Climate readings with warnings, journal, music from a built-in synthesizer, path recording to find your way back, and chess

![Screens](docs/images/screens.png)

## What is in this repository

| Folder | Contents |
| --- | --- |
| `backend/paradox_hw` | Drivers: screen, touch, LED ring, speaker, microphones, sensors, camera, navigation, Bluetooth |
| `backend/paradox_ml` | AI models exported from DEEPCRAFT Studio |
| `frontend/paradox_ui` | Touch interface (LVGL) and the chess engine |
| `patches` | Small edits to Infineon's example project |
| `companion` | Web page for the phone or PC |
| `cad` | Case files to print and to edit |
| `schematics` | Wiring |

## Hardware

- Infineon PSOC Edge E84 AI Kit (KIT_PSE84_AI) with its USB camera module
- 4" 480×320 SPI touchscreen (ST7796S display, XPT2046 touch)
- WS2812 ring with 12 LEDs, 330 Ω resistor and 470 µF capacitor
- 3 W 8 Ω speaker
- 3.7 V 2000 mAh LiPo, TP4056 USB-C charger with protection, 3 A switch and 5 V boost converter

![Block diagram](docs/images/block-diagram.png)

### Wiring

Signals on J14 are 3.3 V. Never connect 5 V to them.

| J14 pin | Port | Goes to |
| --- | --- | --- |
| 3 | P17_5 | Screen RESET |
| 4 | P17_7 | Screen LED (backlight) |
| 5 | P16_1 | Screen SDI and T_DIN |
| 6 | P16_0 | Screen SCK and T_CLK |
| 8 | P16_2 | Screen T_DO |
| 9 | P16_5 | Screen CS |
| 10 | P16_4 | Screen T_CS |
| 11 | P16_7 | Screen DC/RS |
| 12 | P16_6 | LED ring DIN, through 330 Ω |
| 19 | 3V3 | Screen VCC |
| 20 | GND | Common ground |

The battery goes to J3 (pin 1 is positive), the speaker to J8, the camera to J2, and the LED ring's power to the 5 V boost converter. Program the board through J1.

Full drawing: [schematics/paradox-2180-schematic-v2.png](schematics/paradox-2180-schematic-v2.png)

## Build the firmware

Infineon's example and libraries are not included. ModusToolbox downloads them for you.

1. Open Project Creator in ModusToolbox. Pick **KIT_PSE84_AI**, then the example **PSOC Edge MCU: Graphics LVGL Demo**, and click Create.
2. Copy `backend/paradox_hw`, `backend/paradox_ml` and `frontend/paradox_ui` into the project's `proj_cm55/source` folder.
3. Copy `patches/paradox.patch` into the project's main folder. Open a terminal there and run:
   ```bash
   git apply --unidiff-zero --ignore-whitespace paradox.patch
   ```
   If your example version is newer and the patch fails, make the same edits by hand. Lines with `+` are added and lines with `-` are removed.
4. In Library Manager, select `proj_cm55` and add **emusb-host**, **ml-middleware**, **ml-tflite-micro** and **sensor-motion-bmi270**. Click Update.
5. In Device Configurator, open the System tab and find **CLK_HF8**. Set its source to **CLK_PATH4** and its divider to **1**, then save. The USB camera needs this clock.
6. Connect the board through **J1**, build, and program it.
7. Open a serial terminal at 115200 baud. The `[io]` lines should say that the LED data pin is `ok`.
8. On the first start, tap the three crosses on the screen. The terminal prints six `#define` lines. Paste them into `paradox_hw/p2180_touch.h`, set `P2180_TOUCH_CAL` to `0`, then build and program again. If you skip this, the crosses come back at every start.

Built with ModusToolbox 3.9, version 2.7.0 of the example, LVGL 9.5.0 and mtb-dsl-pse8xxgp 1.8.0.

### Settings you may want to change

- LED ring pin, color and brightness: `paradox_hw/p2180_io_config.h`
- Camera rotation: `P2180_CAM_TURN` in `paradox_hw/p2180_camera.h`
- Temperature offset: `P2180_TEMP_OFFSET_C` in `paradox_hw/p2180_env.c`
- Fall impact limit: `P2180_FALL_IMPACT_G` in `paradox_hw/p2180_fall.h`
- Anti-theft code: `2180` at first. Change it in Settings on the device.

## Connect your phone or PC

1. Open `companion/index.html` in Chrome or Edge. On an Android phone, the page must be hosted on an `https` address. It doesn't work in iPhone browsers without Web Bluetooth.
2. Tap **Connect** and choose **Paradox 2180**.
3. Type the 6-digit code shown under Settings on the device.

## Known limits

- The battery icon always shows 100%, because the charge isn't measured yet.
- The voice memo button in the journal doesn't record sound yet.
- Notes, pictures and the ring color are lost when the device restarts.
- If the magnetometer isn't found at start-up, navigation uses the gyroscope only.
- Fall detection is a prototype. Don't rely on it as a medical or safety device.

## License

[MIT](LICENSE) for my own code, by Jorge González. The files in `backend/paradox_ml` were generated by DEEPCRAFT Studio and follow its terms. See [THIRD_PARTY.md](THIRD_PARTY.md) for the other software this project uses.
