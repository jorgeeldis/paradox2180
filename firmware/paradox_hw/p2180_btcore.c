/* Paradox 2180 - BLE peripheral. See p2180_btcore.h. */
#include "p2180_btcore.h"
#include <string.h>

/* ---- helpers ---------------------------------------------------------------- */
static uint16_t rd16(const uint8_t *p) { return (uint16_t)(p[0] | (p[1] << 8)); }
static void     wr16(uint8_t *p, uint16_t v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); }

/* ---- state ------------------------------------------------------------------- */
static bt_io_t  s_io;
static uint8_t  s_pkt[4U + 1100U];          /* one H4 packet from the controller */
static uint32_t s_pkt_n;

static uint16_t s_wait_op;                  /* command waiting for its result */
static bool     s_wait_done;
static int      s_wait_status;
static uint8_t *s_wait_ret, s_wait_max;

static uint16_t s_acl_len = 27U;            /* controller buffer size and count */
static int32_t  s_acl_total = 1, s_acl_free = 1;

static bool     s_conn, s_adv_wanted, s_adv_restart;
static uint16_t s_handle, s_mtu, s_cccd;
static uint8_t  s_l2[4U + 600U];            /* L2CAP reassembly */
static uint32_t s_l2_n;
static uint8_t  s_rsp[4U + BT_MTU];         /* reply waiting for buffer space */
static uint32_t s_rsp_n;
static char     s_name[24];

/* ---- GATT database -------------------------------------------------------------- */
#define UUID128(x)  0x21, 0x30, 0x38, 0x31, 0x32, 0x58, 0x4f, 0x44, 0x41, 0x52, 0x41, 0x50, (x), 0x00, 0x18, 0xa2
static const uint8_t SVC_UUID[16] = { UUID128(0x01) };
static const uint8_t TX_UUID[16]  = { UUID128(0x02) };
static const uint8_t RX_UUID[16]  = { UUID128(0x03) };

enum { H_GAP = 1, H_NAME_D, H_NAME, H_APP_D, H_APP, H_GATT, H_SVC, H_TX_D, H_TX, H_CCCD, H_RX_D, H_RX, H_END = H_RX };

static const uint8_t V_GAP[]    = { 0x00, 0x18 };
static const uint8_t V_GATT[]   = { 0x01, 0x18 };
static const uint8_t V_NAME_D[] = { 0x02, H_NAME, 0, 0x00, 0x2A };          /* read */
static const uint8_t V_APP_D[]  = { 0x02, H_APP, 0, 0x01, 0x2A };
static const uint8_t V_APP[]    = { 0x40, 0x00 };                           /* generic phone */
static const uint8_t V_TX_D[]   = { 0x10, H_TX, 0, UUID128(0x02) };         /* notify */
static const uint8_t V_RX_D[]   = { 0x0C, H_RX, 0, UUID128(0x03) };         /* write, write without response */

typedef struct { uint16_t t16; const uint8_t *t128; const uint8_t *val; uint8_t len; } attr_t;

static attr_t attr(uint16_t h)
{
    static uint8_t cccd[2];
    switch (h) {
    case H_GAP:    return (attr_t){ 0x2800, NULL, V_GAP, sizeof V_GAP };
    case H_NAME_D: return (attr_t){ 0x2803, NULL, V_NAME_D, sizeof V_NAME_D };
    case H_NAME:   return (attr_t){ 0x2A00, NULL, (const uint8_t *)s_name, (uint8_t)strlen(s_name) };
    case H_APP_D:  return (attr_t){ 0x2803, NULL, V_APP_D, sizeof V_APP_D };
    case H_APP:    return (attr_t){ 0x2A01, NULL, V_APP, sizeof V_APP };
    case H_GATT:   return (attr_t){ 0x2800, NULL, V_GATT, sizeof V_GATT };
    case H_SVC:    return (attr_t){ 0x2800, NULL, SVC_UUID, 16 };
    case H_TX_D:   return (attr_t){ 0x2803, NULL, V_TX_D, sizeof V_TX_D };
    case H_TX:     return (attr_t){ 0, TX_UUID, NULL, 0 };
    case H_CCCD:   wr16(cccd, s_cccd); return (attr_t){ 0x2902, NULL, cccd, 2 };
    case H_RX_D:   return (attr_t){ 0x2803, NULL, V_RX_D, sizeof V_RX_D };
    default:       return (attr_t){ 0, RX_UUID, NULL, 0 };
    }
}

static uint16_t svc_end(uint16_t h) { return h == H_GAP ? H_APP : h == H_GATT ? H_GATT : H_END; }

/* The 128-bit form of a 16-bit UUID, little-endian. */
static bool type_is(const attr_t *a, const uint8_t *u, uint32_t n)
{
    static const uint8_t BASE[12] = { 0xFB, 0x34, 0x9B, 0x5F, 0x80, 0x00, 0x00, 0x80, 0x00, 0x10, 0x00, 0x00 };
    if (a->t128) return n == 16U && memcmp(u, a->t128, 16) == 0;
    if (n == 2U) return rd16(u) == a->t16;
    return n == 16U && memcmp(u, BASE, 12) == 0 && rd16(u + 12) == a->t16 && u[14] == 0 && u[15] == 0;
}

/* ---- sending --------------------------------------------------------------------- */
static uint32_t frags(uint32_t n) { return (n + s_acl_len - 1U) / s_acl_len; }

/* pdu starts with the 4-byte L2CAP header. The caller checked the buffer count. */
static void acl_send(const uint8_t *pdu, uint32_t n)
{
    uint8_t h[5];
    for (uint32_t off = 0U; off < n; ) {
        uint32_t k = n - off;
        if (k > s_acl_len) k = s_acl_len;
        h[0] = 0x02;
        wr16(&h[1], (uint16_t)(s_handle | (off ? 0x1000U : 0x0000U)));
        wr16(&h[3], (uint16_t)k);
        s_io.tx(h, 5U);
        s_io.tx(pdu + off, k);
        s_acl_free--;
        off += k;
    }
}

static void rsp_flush(void)
{
    if (s_rsp_n && s_conn && s_acl_free >= (int32_t)frags(s_rsp_n)) { acl_send(s_rsp, s_rsp_n); s_rsp_n = 0U; }
}

/* A phone waits for each reply before it asks again, so one slot is enough. */
static void l2_reply(uint16_t cid, uint32_t len)
{
    wr16(&s_rsp[0], (uint16_t)len);
    wr16(&s_rsp[2], cid);
    s_rsp_n = 4U + len;
    rsp_flush();
}

uint32_t bt_notify_max(void) { return (uint32_t)s_mtu - 3U; }

bool bt_notify(const uint8_t *d, uint32_t n)
{
    uint8_t p[4U + BT_MTU];
    if (!s_conn || !(s_cccd & 1U) || n > bt_notify_max()) return false;
    int32_t need = (int32_t)frags(7U + n);
    int32_t keep = s_acl_total > 2 ? 1 : 0;                   /* leave room for a reply */
    if (s_rsp_n || (s_acl_free < need + keep && s_acl_free < s_acl_total)) return false;
    wr16(&p[0], (uint16_t)(3U + n));
    wr16(&p[2], 0x0004);
    p[4] = 0x1B;
    wr16(&p[5], H_TX);
    memcpy(&p[7], d, n);
    acl_send(p, 7U + n);
    return true;
}

/* ---- ATT server -------------------------------------------------------------------- */
static void att_error(uint8_t op, uint16_t h, uint8_t code)
{
    uint8_t *r = &s_rsp[4];
    r[0] = 0x01; r[1] = op; wr16(&r[2], h); r[4] = code;
    l2_reply(0x0004, 5U);
}

static void att_write(uint16_t h, const uint8_t *v, uint32_t n)
{
    if (h == H_CCCD && n >= 1U) s_cccd = (uint16_t)(v[0] & 1U);
    else if (h == H_RX && s_io.on_data) s_io.on_data(v, n);
}

static void att_rx(const uint8_t *p, uint32_t n)
{
    if (n < 1U) return;
    uint8_t *r = &s_rsp[4];
    const uint32_t room = s_mtu;
    const uint8_t op = p[0];
    uint32_t len = 0U;

    switch (op) {
    case 0x02: {                                              /* exchange MTU */
        if (n < 3U) break;
        uint16_t m = rd16(&p[1]);
        r[0] = 0x03; wr16(&r[1], BT_MTU);
        l2_reply(0x0004, 3U);
        s_mtu = m < 23U ? 23U : (m > BT_MTU ? BT_MTU : m);
        return;
    }
    case 0x04: {                                              /* find information */
        if (n < 5U) break;
        uint16_t a = rd16(&p[1]), b = rd16(&p[3]);
        if (a == 0U || a > b) { att_error(op, a, 0x01); return; }
        r[0] = 0x05; r[1] = 0U; len = 2U;
        for (uint32_t h = a; h <= b && h <= H_END; h++) {
            attr_t t = attr((uint16_t)h);
            uint8_t fmt = t.t128 ? 2U : 1U, ul = t.t128 ? 16U : 2U;
            if (r[1] == 0U) r[1] = fmt;
            if (r[1] != fmt || len + 2U + ul > room) break;
            wr16(&r[len], (uint16_t)h);
            if (t.t128) memcpy(&r[len + 2U], t.t128, 16); else wr16(&r[len + 2U], t.t16);
            len += 2U + ul;
        }
        if (len == 2U) { att_error(op, a, 0x0A); return; }
        l2_reply(0x0004, len);
        return;
    }
    case 0x06: {                                              /* find service by UUID */
        if (n < 7U) break;
        uint16_t a = rd16(&p[1]), b = rd16(&p[3]);
        if (a == 0U || a > b) { att_error(op, a, 0x01); return; }
        r[0] = 0x07; len = 1U;
        if (rd16(&p[5]) == 0x2800U) {
            for (uint32_t h = a; h <= b && h <= H_END; h++) {
                attr_t t = attr((uint16_t)h);
                if (t.t16 != 0x2800U || t.len != n - 7U || memcmp(t.val, &p[7], t.len) != 0 || len + 4U > room) continue;
                wr16(&r[len], (uint16_t)h); wr16(&r[len + 2U], svc_end((uint16_t)h)); len += 4U;
            }
        }
        if (len == 1U) { att_error(op, a, 0x0A); return; }
        l2_reply(0x0004, len);
        return;
    }
    case 0x08:                                                /* read by type */
    case 0x10: {                                              /* read by group type (services) */
        if (n != 7U && n != 21U) break;
        uint16_t a = rd16(&p[1]), b = rd16(&p[3]);
        if (a == 0U || a > b) { att_error(op, a, 0x01); return; }
        attr_t svc = { 0x2800, NULL, NULL, 0 };
        if (op == 0x10 && !type_is(&svc, &p[5], n - 5U)) { att_error(op, a, 0x10); return; }
        const uint32_t hdr = op == 0x10 ? 4U : 2U;
        r[0] = (uint8_t)(op + 1U); r[1] = 0U; len = 2U;
        for (uint32_t h = a; h <= b && h <= H_END; h++) {
            attr_t t = attr((uint16_t)h);
            if (!type_is(&t, &p[5], n - 5U)) continue;
            if (!t.val) { if (len == 2U) { att_error(op, (uint16_t)h, 0x02); return; } break; }
            uint32_t vl = t.len;
            if (vl > room - 2U - hdr) vl = room - 2U - hdr;
            if (r[1] == 0U) r[1] = (uint8_t)(hdr + vl);
            if (r[1] != hdr + vl || len + hdr + vl > room) break;
            wr16(&r[len], (uint16_t)h);
            if (op == 0x10) wr16(&r[len + 2U], svc_end((uint16_t)h));
            memcpy(&r[len + hdr], t.val, vl);
            len += hdr + vl;
        }
        if (len == 2U) { att_error(op, a, 0x0A); return; }
        l2_reply(0x0004, len);
        return;
    }
    case 0x0A:                                                /* read */
    case 0x0C: {                                              /* read blob */
        if (n < (op == 0x0A ? 3U : 5U)) break;
        uint16_t h = rd16(&p[1]), off = op == 0x0C ? rd16(&p[3]) : 0U;
        if (h == 0U || h > H_END) { att_error(op, h, 0x01); return; }
        attr_t t = attr(h);
        if (!t.val) { att_error(op, h, 0x02); return; }
        if (off > t.len) { att_error(op, h, 0x07); return; }
        uint32_t vl = (uint32_t)t.len - off;
        if (vl > room - 1U) vl = room - 1U;
        r[0] = (uint8_t)(op + 1U);
        memcpy(&r[1], t.val + off, vl);
        l2_reply(0x0004, 1U + vl);
        return;
    }
    case 0x12:                                                /* write */
    case 0x52: {                                              /* write without response */
        if (n < 3U) break;
        uint16_t h = rd16(&p[1]);
        bool ok = h == H_CCCD || h == H_RX;
        if (op == 0x12) {
            if (!ok) { att_error(op, h, h == 0U || h > H_END ? 0x01 : 0x03); return; }
            r[0] = 0x13;
            l2_reply(0x0004, 1U);
        }
        if (ok) att_write(h, &p[3], n - 3U);
        return;
    }
    case 0x1E: return;                                        /* confirmation: nothing to do */
    default:
        if (op & 0x40U) return;                               /* unknown command: no reply */
        att_error(op, 0U, 0x06);                              /* not supported */
        return;
    }
    att_error(op, 0U, 0x04);                                  /* malformed */
}

/* ---- L2CAP ------------------------------------------------------------------------------ */
static void l2_rx(uint16_t cid, const uint8_t *p, uint32_t n)
{
    uint8_t *r = &s_rsp[4];
    if (cid == 0x0004) att_rx(p, n);
    else if (cid == 0x0005 && n >= 4U && p[0] != 0x01 && p[0] != 0x13) {     /* signalling: decline */
        r[0] = 0x01; r[1] = p[1]; wr16(&r[2], 2); wr16(&r[4], 0);
        l2_reply(0x0005, 6U);
    } else if (cid == 0x0006 && n >= 1U && p[0] == 0x01) {                   /* pairing: not supported */
        r[0] = 0x05; r[1] = 0x05;
        l2_reply(0x0006, 2U);
    }
}

static void acl_rx(const uint8_t *p, uint32_t n)              /* p: handle, length, data */
{
    uint16_t h = rd16(p);
    if (!s_conn || (h & 0x0FFFU) != s_handle) return;
    p += 4; n -= 4U;
    if (((h >> 12) & 3U) != 1U) s_l2_n = 0U;                  /* first piece */
    else if (s_l2_n == 0U) return;                            /* rest of something dropped */
    if (s_l2_n + n > sizeof s_l2) { s_l2_n = 0U; return; }
    memcpy(&s_l2[s_l2_n], p, n);
    s_l2_n += n;
    if (s_l2_n < 4U) return;
    uint32_t want = 4U + rd16(s_l2);
    if (want > sizeof s_l2) { s_l2_n = 0U; return; }
    if (s_l2_n >= want) { s_l2_n = 0U; l2_rx(rd16(&s_l2[2]), &s_l2[4], want - 4U); }
}

/* ---- HCI events ---------------------------------------------------------------------------- */
static void link_down(void)
{
    s_conn = false;
    s_cccd = 0U; s_l2_n = 0U; s_rsp_n = 0U; s_mtu = 23U;
    s_acl_free = s_acl_total;
    s_adv_restart = s_adv_wanted;
    if (s_io.on_link) s_io.on_link(false);
}

static void cmd_done(uint16_t op, int status, const uint8_t *ret, uint32_t n)
{
    if (op != s_wait_op || s_wait_done) return;
    s_wait_status = status;
    if (s_wait_ret) memcpy(s_wait_ret, ret, n < s_wait_max ? n : s_wait_max);
    s_wait_done = true;
}

static void evt_rx(uint8_t ev, const uint8_t *p, uint32_t n)
{
    switch (ev) {
    case 0x0E: if (n >= 3U) cmd_done(rd16(&p[1]), n > 3U ? p[3] : 0, &p[4], n > 4U ? n - 4U : 0U); break;
    case 0x0F: if (n >= 4U) cmd_done(rd16(&p[2]), p[0], NULL, 0U); break;
    case 0x05: if (n >= 4U && s_conn && rd16(&p[1]) == s_handle) link_down(); break;
    case 0x13:
        for (uint32_t i = 0U; n >= 1U && i < p[0] && 1U + 4U * (i + 1U) <= n; i++)
            if (s_conn && rd16(&p[1U + 4U * i]) == s_handle) s_acl_free += rd16(&p[3U + 4U * i]);
        if (s_acl_free > s_acl_total) s_acl_free = s_acl_total;
        break;
    case 0x3E:
        if ((p[0] == 0x01 || p[0] == 0x0A) && n >= 12U) {     /* connection complete */
            if (p[1] != 0U) { s_adv_restart = s_adv_wanted; break; }
            s_handle = rd16(&p[2]) & 0x0FFFU;
            s_conn = true;
            s_mtu = 23U; s_cccd = 0U; s_l2_n = 0U; s_rsp_n = 0U;
            s_acl_free = s_acl_total;
            if (s_io.on_link) s_io.on_link(true);
        } else if (p[0] == 0x05 && n >= 3U) {                 /* encryption key request: we have none */
            uint8_t c[6] = { 0x01, 0x1B, 0x20, 0x02, p[1], p[2] };
            s_io.tx(c, 6U);
        }
        break;
    default: break;
    }
}

/* ---- H4 packets -------------------------------------------------------------------------------- */
static void rx_pump(void)
{
    uint8_t b[64];
    uint32_t n;
    while ((n = s_io.rx(b, sizeof b)) > 0U) {
        for (uint32_t i = 0U; i < n; i++) {
            if (s_pkt_n == 0U && b[i] != 0x04 && b[i] != 0x02) continue;      /* resync */
            s_pkt[s_pkt_n++] = b[i];
            uint32_t want;
            if (s_pkt[0] == 0x04) { if (s_pkt_n < 3U) continue; want = 3U + s_pkt[2]; }
            else                  { if (s_pkt_n < 5U) continue; want = 5U + rd16(&s_pkt[3]); }
            if (want > sizeof s_pkt) { s_pkt_n = 0U; continue; }
            if (s_pkt_n < want) continue;
            s_pkt_n = 0U;
            if (s_pkt[0] == 0x04) { if (want > 3U) evt_rx(s_pkt[1], &s_pkt[3], want - 3U); }
            else acl_rx(&s_pkt[1], want - 1U);
        }
    }
}

void bt_poll(void)
{
    rx_pump();
    rsp_flush();
    if (s_adv_restart) { s_adv_restart = false; (void)bt_advertise(true); }
}

int bt_cmd(uint16_t op, const void *param, uint8_t len, uint8_t *ret, uint8_t ret_max, uint32_t timeout_ms)
{
    uint8_t h[4] = { 0x01, (uint8_t)op, (uint8_t)(op >> 8), len };
    s_wait_op = op; s_wait_done = false; s_wait_ret = ret; s_wait_max = ret_max;
    s_io.tx(h, 4U);
    if (len) s_io.tx(param, len);
    uint32_t t0 = s_io.now();
    for (;;) {
        rx_pump();
        if (s_wait_done) break;
        if (s_io.now() - t0 > timeout_ms) { s_wait_op = 0U; s_wait_ret = NULL; return -1; }
        s_io.sleep(1U);
    }
    s_wait_op = 0U; s_wait_ret = NULL;
    return s_wait_status;
}

/* ---- set-up ------------------------------------------------------------------------------------------ */
void bt_open(const bt_io_t *io)
{
    s_io = *io;
    s_pkt_n = 0U; s_conn = false; s_adv_wanted = s_adv_restart = false;
    s_mtu = 23U; s_cccd = 0U; s_rsp_n = 0U; s_l2_n = 0U;
}

bool bt_start(const char *name)
{
    uint8_t r[8] = { 0 };
    strncpy(s_name, name, sizeof s_name - 1U);

    static const uint8_t EVT[8]    = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x1F, 0x00, 0x20 };   /* + LE events */
    static const uint8_t LE_EVT[8] = { 0x1F, 0, 0, 0, 0, 0, 0, 0 };
    if (bt_cmd(0x0C01, EVT, 8, NULL, 0, 500) != 0) return false;
    if (bt_cmd(0x2001, LE_EVT, 8, NULL, 0, 500) != 0) return false;

    if (bt_cmd(0x2002, NULL, 0, r, 3, 500) != 0) return false;            /* LE buffers */
    s_acl_len = rd16(r); s_acl_total = r[2];
    if (s_acl_len == 0U || s_acl_total == 0) {                            /* shared with classic Bluetooth */
        if (bt_cmd(0x1005, NULL, 0, r, 7, 500) != 0) return false;
        s_acl_len = rd16(r); s_acl_total = rd16(&r[3]);
    }
    if (s_acl_len < 27U || s_acl_total < 1) return false;
    s_acl_free = s_acl_total;

    /* Connectable advertising every 100 ms: flags + service UUID; name in the scan response. */
    static const uint8_t PAR[15] = { 0xA0, 0, 0xA0, 0, 0x00, 0x00, 0x00, 0, 0, 0, 0, 0, 0, 0x07, 0x00 };
    uint8_t d[32];
    if (bt_cmd(0x2006, PAR, 15, NULL, 0, 500) != 0) return false;
    memset(d, 0, sizeof d);
    d[0] = 21; d[1] = 2; d[2] = 0x01; d[3] = 0x06; d[4] = 17; d[5] = 0x07;
    memcpy(&d[6], SVC_UUID, 16);
    if (bt_cmd(0x2008, d, 32, NULL, 0, 500) != 0) return false;
    memset(d, 0, sizeof d);
    uint8_t nl = (uint8_t)strlen(s_name);
    d[0] = (uint8_t)(nl + 2U); d[1] = (uint8_t)(nl + 1U); d[2] = 0x09;
    memcpy(&d[3], s_name, nl);
    return bt_cmd(0x2009, d, 32, NULL, 0, 500) == 0;
}

bool bt_advertise(bool on)
{
    uint8_t v = on ? 1U : 0U;
    s_adv_wanted = on;
    if (!on) s_adv_restart = false;
    if (s_conn && on) return true;                            /* restarts after the disconnect */
    return bt_cmd(0x200A, &v, 1, NULL, 0, 500) == 0;
}

void bt_disconnect(void)
{
    if (!s_conn) return;
    uint8_t c[3] = { (uint8_t)s_handle, (uint8_t)(s_handle >> 8), 0x13 };
    (void)bt_cmd(0x0406, c, 3, NULL, 0, 500);
}

bool bt_connected(void)  { return s_conn; }
bool bt_subscribed(void) { return s_conn && (s_cccd & 1U); }
