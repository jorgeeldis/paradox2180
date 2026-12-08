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
 *   P16_0  TCPWM0 cnt 256   -> flashlight PWM
 *   P17_3  SCB11 SPI MOSI   -> LED data (4 x PL9823, then 12 x WS2812 ring)
 *   P16_2  GPIO, pull-up    -> R button (to GND)
 *   P16_4  GPIO, pull-up    -> G button (to GND)
 *   P16_6  GPIO, pull-up    -> B button (to GND)
 *   P17_4  GPIO, pull-up    -> W button (to GND)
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
#define P2180_LED_PORT          GPIO_PRT17
#define P2180_LED_PIN           3U
#define P2180_LED_HSIOM         P17_3_SCB11_SPI_MOSI
#define P2180_LED_SCB           SCB11
#define P2180_LED_PCLK          PCLK_SCB11_CLOCK_SCB_EN

/* Wire the 4 PL9823 RGB LEDs FIRST, then the 12-LED WS2812 ring.
 * The 4 RGB LEDs show the same animation as the ring (see led_frame()).
 * The buttons have their own built-in lights on the power rail.
 * The driver sends PL9823 timing; each PL9823 regenerates the signal and the
 * WS2812 ring accepts that timing. The other order is not reliable. */
#define P2180_BTN_LED_COUNT     4U
#define P2180_RING_LED_COUNT    12U
#define P2180_LED_COUNT         (P2180_BTN_LED_COUNT + P2180_RING_LED_COUNT)
/* Ring LED that sits at 12 o'clock, and the direction of the chain */
#define P2180_RING_TOP          0U
#define P2180_RING_CLOCKWISE    1
/* Brightness cap, 0..255. 16 LEDs at full white draw ~1 A from the 5 V boost. */
#define P2180_LED_MAX_BRIGHT    110U

/* ---- Flashlight -------------------------------------------------------- */
#define P2180_FLASH_PORT        GPIO_PRT16
#define P2180_FLASH_PIN         0U
#define P2180_FLASH_HSIOM       P16_0_TCPWM0_LINE256
#define P2180_FLASH_TCPWM       TCPWM0
#define P2180_FLASH_CNT         256UL
#define P2180_FLASH_PCLK        PCLK_TCPWM0_CLOCK_COUNTER_EN256
#define P2180_FLASH_PWM_HZ      1000U   /* check what your LED driver's PWM input accepts */
#define P2180_FLASH_ACTIVE_HIGH 1       /* 0 if the driver's input means "off" when high */
#define P2180_SOS_UNIT_MS       200U    /* Morse dot length */

/* ---- Buttons: R, G, B, W (switch to GND, internal pull-up) ------------- */
#define P2180_BTN_PORTS         { GPIO_PRT16, GPIO_PRT16, GPIO_PRT16, GPIO_PRT17 }
#define P2180_BTN_PINS          { 2U, 4U, 6U, 4U }

#endif /* P2180_IO_CONFIG_H */
