/**
 * Paradox 2180 - small Bluetooth LE peripheral: HCI (H4), L2CAP and a GATT
 * server with one service. Written from the Bluetooth Core Specification.
 *
 * No hardware access: bytes go in and out through bt_io_t, so the same file
 * runs on a PC for testing. One connection at a time, no pairing.
 *
 *   Service  a2180001-5041-5241-444f-583231383021
 *     TX     a2180002-...   notify   device -> phone
 *     RX     a2180003-...   write    phone -> device
 */
#ifndef P2180_BTCORE_H
#define P2180_BTCORE_H

#include <stdbool.h>
#include <stdint.h>

#define BT_MTU          247U
#define BT_HCI_RESET    0x0C03U

typedef struct {
    void     (*tx)(const uint8_t *d, uint32_t n);       /* blocking write      */
    uint32_t (*rx)(uint8_t *d, uint32_t max);           /* non-blocking read   */
    void     (*sleep)(uint32_t ms);
    uint32_t (*now)(void);                              /* ms                  */
    void     (*on_link)(bool connected);
    void     (*on_data)(const uint8_t *d, uint32_t n);  /* phone wrote to RX   */
} bt_io_t;

void bt_open(const bt_io_t *io);
/* Send an HCI command and wait for its result. Returns the HCI status, or -1 on
 * timeout. ret (optional) receives the bytes after the status. */
int  bt_cmd(uint16_t op, const void *param, uint8_t len, uint8_t *ret, uint8_t ret_max, uint32_t timeout_ms);
/* Host set-up after the controller is running. Returns false if a step fails. */
bool bt_start(const char *name);
bool bt_advertise(bool on);
void bt_disconnect(void);
void bt_poll(void);                                     /* call every few ms   */
bool bt_connected(void);
bool bt_subscribed(void);
uint32_t bt_notify_max(void);                           /* bytes per notification */
bool bt_notify(const uint8_t *d, uint32_t n);           /* false: busy, try again */

#endif
