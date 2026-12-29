# Paradox 2180 – buttons, LEDs and flashlight wiring

All six signals go on **J14**, the 3.3 V I/O expansion header. On the stock kit, J14 is the DVP camera header. Paradox 2180's OV7675 connects over USB-C instead, so these pins are free.

| Signal | MCU pin | Hardware used | Goes to |
|---|---|---|---|
| Flashlight PWM | P16_0 | TCPWM0 counter 256 | PWM/EN input of the LED driver |
| LED data | P17_3 | SCB11 SPI MOSI | DIN of the NeoPixel ring (12 x WS2812) |
| R button | P16_2 | GPIO, internal pull-up | Button → GND |
| G button | P16_4 | GPIO, internal pull-up | Button → GND |
| B button | P16_6 | GPIO, internal pull-up | Button → GND |
| W button | P17_4 | GPIO, internal pull-up | Button → GND |
| GND | – | J14 GND | Common ground with the 5 V boost / LED driver |

Nothing else on the board uses these pins once the DVP camera header is empty. Don't plug a DVP camera into J14 while this wiring is connected.

## Buttons

Wire each button between its pin and GND; the firmware turns on the internal pull-ups. If your button PCB has its own pull-up resistors, they must go to **3.3 V**, never 5 V. Pull-down resistors won't work, because the buttons are read as active-low. The firmware debounces in software (20 ms).

## NeoPixel ring

One 12-LED WS2812 (NeoPixel) ring on the back. The firmware sends WS2812 timing (2.5 MHz SPI, 3 bits per LED bit, GRB order). The lights inside the buttons are separate: they only take power from the rail and have no data line.

- P17_3 → 330 Ω (optional on a short wire) → ring DIN. Ring DOUT left open.
- Ring 5V and GND from the boost converter. GND is common with the board (J14 GND).
- 470–1000 µF across 5 V / GND at the ring (recommended).

The data line is 3.3 V, a little under what a 5 V LED expects as a "high" (about 3.5 V). With a short wire it usually works. If you see flicker or random colors, feed the ring's 5V pad through a small diode (1N4148/1N4001, ~4.3 V).

Brightness is capped at `P2180_LED_MAX_BRIGHT` (110 of 255), about 0.3 A at full white.

## Flashlight

P16_0 gives a 1 kHz, 3.3 V, active-high PWM signal. Check that your driver's PWM/EN input accepts that. Frequency and polarity are set in `p2180_io_config.h`. Add a 100 kΩ pull-down on the driver's input so the light stays off while the MCU boots.

## Checking it

Open the KitProg COM port at 115200 baud. At boot you should see:

```
[io] clock group 1: ... Hz / ... = ... Hz, LED SPI 2500000 Hz
[io] flashlight PWM 1000 Hz, period ... counts
[io] LED chain: 12 LEDs
```

Each button press should act in the UI, and the ring should glow slowly green at idle.
