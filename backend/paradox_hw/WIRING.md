# Paradox 2180 – buttons, LEDs and flashlight wiring

All six signals go on **J14**, the 3.3 V I/O expansion header. On the stock kit, J14 is the DVP camera header. Paradox 2180's OV7675 connects over USB-C instead, so these pins are free.

| Signal | MCU pin | Hardware used | Goes to |
|---|---|---|---|
| Flashlight PWM | P16_0 | TCPWM0 counter 256 | PWM/EN input of the LED driver |
| LED data | P17_3 | SCB11 SPI MOSI | Data in of the first PL9823 (through a 74AHCT125) |
| R button | P16_2 | GPIO, internal pull-up | Button → GND |
| G button | P16_4 | GPIO, internal pull-up | Button → GND |
| B button | P16_6 | GPIO, internal pull-up | Button → GND |
| W button | P17_4 | GPIO, internal pull-up | Button → GND |
| GND | – | J14 GND | Common ground with the 5 V boost / LED driver |

Nothing else on the board uses these pins once the DVP camera header is empty. Don't plug a DVP camera into J14 while this wiring is connected.

## Buttons

Wire each button between its pin and GND; the firmware turns on the internal pull-ups. If your button PCB has its own pull-up resistors, they must go to **3.3 V**, never 5 V. Pull-down resistors won't work, because the buttons are read as active-low. The firmware debounces in software (20 ms).

## LED chain

5 V → **4 × PL9823** (the button lights, in R, G, B, W order) → **12 × WS2812 ring**. Wire the PL9823s **first**:
- The firmware sends PL9823 timing.
- Each PL9823 regenerates the signal, and the ring accepts that timing.
- In the opposite order the PL9823s get WS2812 timing, which they can misread.

At 5 V the LEDs want about 3.5 V as a "high", and the MCU gives 3.3 V. It often works, but not reliably. A **74AHCT125** (or 74HCT125) powered from 5 V, between P17_3 and the first LED, fixes that. Also add:
- a 330 Ω resistor in series with the data line
- a 470–1000 µF capacitor across 5 V / GND at the first LED

Brightness is capped at `P2180_LED_MAX_BRIGHT` (110 of 255), which keeps full white well under 1 A.

## Flashlight

P16_0 gives a 1 kHz, 3.3 V, active-high PWM signal. Check that your driver's PWM/EN input accepts that. Frequency and polarity are set in `p2180_io_config.h`. Add a 100 kΩ pull-down on the driver's input so the light stays off while the MCU boots.

## Checking it

Open the KitProg COM port at 115200 baud. At boot you should see:

```
[io] clock group 1: ... Hz / ... = ... Hz, LED SPI 29xxxxx Hz
[io] flashlight PWM 1000 Hz, period ... counts
[io] LED chain: 16 LEDs
```

Each button press should briefly brighten that button's light and act in the UI.
