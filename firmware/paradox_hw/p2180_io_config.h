/**
 * Paradox 2180 - board I/O configuration (buttons, LEDs, flashlight).
 *
 * Everything that depends on wiring lives here, so a rewire is a change in
 * this file only.
 *
 * All six signals are on the 3.3 V expansion header J14. On the stock kit
 * these pins carry the DVP camera bus, but Paradox 2180 uses a USB-C
 * OV7675 camera, so they are free.
 *
 *   The flashlight is the LED ring itself, in white (P2180_FLASH_IS_RING).
 *   P16_3 and P17_4 (old flashlight pins) are damaged: leave them empty.
 *   P16_6  GPIO (J14 pin 12) -> LED data (12 x WS2812 NeoPixel ring; P17_3 is damaged)
 *   P11_1  GPIO, pull-up    -> R button (to GND; P16_2 is now touch MISO)
 *   P16_4  GPIO, pull-up    -> G button (to GND)
 *   P16_6  B button in the old layout, now the LED ring
 *   P17_4  W button in the old layout, damaged
 */
#ifndef P2180_IO_CONFIG_H
#define P2180_IO_CONFIG_H

/* ---- Shared clock ------------------------------------------------------ */
/* SCB11 and TCPWM0 counter 256 are both in peripheral clock group 1. The
 * BSP uses 8-bit dividers 0..3 and all four 16-bit dividers of that group,
 * so both peripherals share the last free one: 8-bit divider 4. */
#define P2180_CLK_GROUP         (1U)
#define P2180_CLK_DIV_TYPE      CY_SYSCLK_DIV_8_BIT
#define P2180_CLK_DIV_NUM       4U

/* ---- LED chain --------------------------------------------------------- */
#define P2180_LED_PORT          GPIO_PRT16
#define P2180_LED_PIN           6U
#define P2180_LED_PIN_NAME      "P16_6"
/* only used to measure the shared clock below */
#define P2180_LED_PCLK          PCLK_SCB11_CLOCK_SCB_EN

/* One 12-LED WS2812 (NeoPixel) ring on the back, data from P16_6.
 * The buttons have their own built-in lights on the power rail. */
#define P2180_RING_LED_COUNT    12U
#define P2180_LED_COUNT         P2180_RING_LED_COUNT
/* Ring LED that sits at 12 o'clock, and the direction of the chain */
#define P2180_RING_TOP          0U
#define P2180_RING_CLOCKWISE    1
/* Color of the ring when nothing else is going on: it is always on. Can be
 * changed in Settings until the next restart; this is the start-up color. */
#define P2180_RING_COLOR        0x28FF5AUL      /* 0xRRGGBB, glow green */
/* Brightness cap, 0..255. 12 LEDs at full white draw ~0.3 A from the 5 V boost. */
#define P2180_LED_MAX_BRIGHT    110U

/* ---- Flashlight -------------------------------------------------------- */
/* 1: the LED ring turns white as the flashlight, and no flashlight pin is used.
 * 0: a separate LED driver on the pin below. */
#ifndef P2180_FLASH_IS_RING
#define P2180_FLASH_IS_RING     1
#endif
/* White level at 100 %, 0..255. 150 draws ~0.4 A from the 5 V boost. Going
 * higher also heats the ring, which sits in PLA. */
#define P2180_RING_WHITE_MAX    150U
#define P2180_FLASH_PORT        GPIO_PRT17
#define P2180_FLASH_PIN         4U
#define P2180_FLASH_PIN_NAME    "P17_4"
#define P2180_FLASH_HSIOM       P17_4_TCPWM0_LINE_COMPL260
#define P2180_FLASH_TCPWM       TCPWM0
#define P2180_FLASH_CNT         260UL
#define P2180_FLASH_PCLK        PCLK_TCPWM0_CLOCK_COUNTER_EN260
#define P2180_FLASH_PWM_HZ      1000U   /* check what your LED driver's PWM input accepts */
#define P2180_FLASH_ACTIVE_HIGH 1       /* 0 if the driver's input means "off" when high */
#define P2180_SOS_UNIT_MS       200U    /* Morse dot length */

/* ---- Buttons: R, G, B, W (switch to GND, internal pull-up) ------------- */
/* Physical buttons. 0 = not fitted: their pins are left alone. */
#ifndef P2180_USE_BUTTONS
#define P2180_USE_BUTTONS       0
#endif
#define P2180_BTN_PORTS         { GPIO_PRT11, GPIO_PRT16, GPIO_PRT16, GPIO_PRT17 }
#define P2180_BTN_PINS          { 1U, 4U, 6U, 4U }

#endif /* P2180_IO_CONFIG_H */
