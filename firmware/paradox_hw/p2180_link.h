/**
 * Paradox 2180 - Bluetooth link to a phone or PC.
 *
 * CYW55513 radio on SCB4 (HCI UART) -> p2180_btcore.c -> text lines.
 * Every message is one JSON object per line. The phone must first send the
 * 6-digit code shown on Paradox's screen; until then it receives nothing.
 */
#ifndef P2180_LINK_H
#define P2180_LINK_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    bool ready;             /* radio firmware loaded, advertising */
    bool connected;         /* a phone or PC is connected         */
    bool trusted;           /* ... and entered the right code     */
    char code[7];           /* 6 digits, new at every boot        */
} p2180_link_state_t;

void p2180_link_init(void);
void p2180_link_enable(bool on);                    /* Bluetooth switch in Settings */
void p2180_link_state(p2180_link_state_t *s);
/* Queue one line (printf style, no newline). False if nobody listens or it doesn't fit. */
bool p2180_link_send(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
uint32_t p2180_link_free(void);                     /* bytes free in the send queue */
/* Text -> JSON string body: escapes quotes, backslashes and control characters. */
void p2180_link_escape(char *out, uint32_t max, const char *in);
/* Next command line from a trusted phone, for the UI task. */
bool p2180_link_cmd_get(char *out, uint32_t max);

#endif
