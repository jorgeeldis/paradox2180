/* Paradox 2180 - Bluetooth link. See p2180_link.h. */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "cy_pdl.h"
#include "cybsp.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "p2180_btcore.h"
#include "p2180_link.h"

#define LINK_TASK_STACK     1024U       /* words */
#define LINK_TASK_PRIO      2U          /* below the GFX task */
#define TXQ_SIZE            8192U
#define LINE_MAX            640U
#define CMD_MAX             200U
#define TRUST_TIMEOUT_MS    60000U      /* no code in this time: disconnect */
#define TRIES_MAX           5U

/* Radio firmware image, part of the kit's board support package. */
extern const uint8_t brcm_patchram_buf[];
extern const int     brcm_patch_ram_length;

/* ---- HCI UART: SCB4, 115200 baud, hardware flow control ------------------------- */
static uint32_t now_ms(void) { return (uint32_t)(xTaskGetTickCount() * portTICK_PERIOD_MS); }
static void     sleep_ms(uint32_t ms) { vTaskDelay(pdMS_TO_TICKS(ms)); }

static void uart_tx(const uint8_t *d, uint32_t n)
{
    uint32_t t0 = now_ms();
    while (n) {
        uint32_t k = Cy_SCB_UART_PutArray(CYBSP_BT_UART_HW, (void *)d, n);
        d += k; n -= k;
        if (k) t0 = now_ms();
        else if (now_ms() - t0 > 500U) return;                /* radio is stuck: the command times out */
        else sleep_ms(1U);
    }
}

static uint32_t uart_rx(uint8_t *d, uint32_t max) { return Cy_SCB_UART_GetArray(CYBSP_BT_UART_HW, d, max); }

static bool uart_init(void)
{
    Cy_SysClk_PeriGroupSlaveInit(CY_MMIO_SCB4_PERI_NR, CY_MMIO_SCB4_GROUP_NR,
                                 CY_MMIO_SCB4_SLAVE_NR, CY_MMIO_SCB4_CLK_HF_NR);
    Cy_SysClk_PeriPclkAssignDivider(PCLK_SCB4_CLOCK_SCB_EN, CYBSP_BT_UART_CLK_DIV_HW, CYBSP_BT_UART_CLK_DIV_NUM);
    Cy_SCB_UART_Disable(CYBSP_BT_UART_HW, NULL);
    if (Cy_SCB_UART_Init(CYBSP_BT_UART_HW, &CYBSP_BT_UART_config, NULL) != CY_SCB_UART_SUCCESS) return false;
    Cy_SCB_UART_Enable(CYBSP_BT_UART_HW);

    Cy_GPIO_Pin_FastInit(CYBSP_BT_UART_RX_PORT,  CYBSP_BT_UART_RX_PIN,  CY_GPIO_DM_HIGHZ,         1U, P10_0_SCB4_UART_RX);
    Cy_GPIO_Pin_FastInit(CYBSP_BT_UART_TX_PORT,  CYBSP_BT_UART_TX_PIN,  CY_GPIO_DM_STRONG_IN_OFF, 1U, P10_1_SCB4_UART_TX);
    Cy_GPIO_Pin_FastInit(CYBSP_BT_UART_CTS_PORT, CYBSP_BT_UART_CTS_PIN, CY_GPIO_DM_HIGHZ,         0U, P10_2_SCB4_UART_CTS);
    Cy_GPIO_Pin_FastInit(CYBSP_BT_UART_RTS_PORT, CYBSP_BT_UART_RTS_PIN, CY_GPIO_DM_STRONG_IN_OFF, 0U, P10_3_SCB4_UART_RTS);
    Cy_GPIO_Pin_FastInit(CYBSP_BT_DEVICE_WAKE_PORT, CYBSP_BT_DEVICE_WAKE_PIN, CY_GPIO_DM_STRONG,  0U, HSIOM_SEL_GPIO);   /* stay awake */
    return true;
}

static void radio_power(bool on)
{
    Cy_GPIO_Pin_FastInit(CYBSP_BT_POWER_PORT, CYBSP_BT_POWER_PIN, CY_GPIO_DM_STRONG, on ? 1U : 0U, HSIOM_SEL_GPIO);
}

/* Reset the radio, load its firmware (a list of ready-made HCI commands), reset again. */
static bool radio_boot(void)
{
    radio_power(false);
    sleep_ms(50U);
    radio_power(true);
    sleep_ms(200U);
    Cy_SCB_UART_ClearRxFifo(CYBSP_BT_UART_HW);

    int r = -1;
    for (uint32_t i = 0U; i < 5U && r != 0; i++) r = bt_cmd(BT_HCI_RESET, NULL, 0U, NULL, 0U, 300U);
    if (r != 0) { printf("[link] radio does not answer (%d)\r\n", r); return false; }

    uint32_t t0 = now_ms();
    if (bt_cmd(0xFC2EU, NULL, 0U, NULL, 0U, 500U) != 0) { printf("[link] download mode refused\r\n"); return false; }
    const uint8_t *p = brcm_patchram_buf, *end = p + brcm_patch_ram_length;
    while (p + 3 <= end) {
        uint16_t op = (uint16_t)(p[0] | (p[1] << 8));
        r = bt_cmd(op, p + 3, p[2], NULL, 0U, 1000U);
        if (r != 0) { printf("[link] firmware load failed at byte %d (%d)\r\n", (int)(p - brcm_patchram_buf), r); return false; }
        p += 3 + p[2];
    }
    sleep_ms(300U);                                           /* the new firmware starts */
    r = -1;
    for (uint32_t i = 0U; i < 5U && r != 0; i++) r = bt_cmd(BT_HCI_RESET, NULL, 0U, NULL, 0U, 300U);
    printf("[link] radio firmware %s in %lu ms\r\n", r == 0 ? "loaded" : "did not start", (unsigned long)(now_ms() - t0));
    return r == 0;
}

/* ---- state ------------------------------------------------------------------------------- */
static p2180_link_state_t s_st;
static volatile bool s_enable = true;
static bool     s_drop;                                       /* disconnect from the task loop */
static uint32_t s_tries, s_link_t;

CY_SECTION(".cy_socmem_data") static uint8_t s_txq[TXQ_SIZE];
static volatile uint32_t s_head, s_tail;                      /* free-running */
static QueueHandle_t s_cmdq;
static char     s_line[CMD_MAX];
static uint32_t s_line_n;

void p2180_link_state(p2180_link_state_t *s) { taskENTER_CRITICAL(); *s = s_st; taskEXIT_CRITICAL(); }
void p2180_link_enable(bool on) { s_enable = on; }
uint32_t p2180_link_free(void) { return TXQ_SIZE - (s_head - s_tail); }

static bool txq_put(const char *d, uint32_t n)
{
    bool ok = false;
    taskENTER_CRITICAL();
    if (TXQ_SIZE - (s_head - s_tail) >= n) {
        for (uint32_t i = 0U; i < n; i++) s_txq[(s_head + i) % TXQ_SIZE] = (uint8_t)d[i];
        s_head += n;
        ok = true;
    }
    taskEXIT_CRITICAL();
    return ok;
}

/* Called from the UI task only (static line buffer). */
bool p2180_link_send(const char *fmt, ...)
{
    static char line[LINE_MAX];
    if (!s_st.trusted) return false;
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(line, sizeof line - 1U, fmt, ap);
    va_end(ap);
    if (n <= 0 || n >= (int)sizeof line - 1) return false;    /* never send half a message */
    line[n++] = '\n';
    return txq_put(line, (uint32_t)n);
}

void p2180_link_escape(char *out, uint32_t max, const char *in)
{
    uint32_t n = 0U;
    for (; *in && n + 7U < max; in++) {
        unsigned char c = (unsigned char)*in;
        if (c == '"' || c == '\\') { out[n++] = '\\'; out[n++] = (char)c; }
        else if (c == '\n')        { out[n++] = '\\'; out[n++] = 'n'; }
        else if (c < 0x20U)        { out[n++] = ' '; }
        else                       out[n++] = (char)c;
    }
    out[n] = '\0';
}

bool p2180_link_cmd_get(char *out, uint32_t max)
{
    static char c[CMD_MAX];
    if (!s_cmdq || xQueueReceive(s_cmdq, c, 0) != pdTRUE) return false;
    snprintf(out, max, "%s", c);
    return true;
}

/* ---- phone -> device ------------------------------------------------------------------------ */
static void on_line(const char *l)
{
    if (s_st.trusted) { (void)xQueueSend(s_cmdq, l, 0); return; }
    if (strncmp(l, "code ", 5) != 0) return;
    if (strcmp(l + 5, s_st.code) == 0) {
        s_st.trusted = true;
        static const char ok[] = "{\"t\":\"hello\",\"name\":\"Paradox 2180\",\"v\":1}\n";
        (void)txq_put(ok, sizeof ok - 1U);
        printf("[link] phone trusted\r\n");
    } else {
        static const char no[] = "{\"t\":\"denied\"}\n";
        (void)txq_put(no, sizeof no - 1U);
        if (++s_tries >= TRIES_MAX) s_drop = true;
    }
}

static void on_data(const uint8_t *d, uint32_t n)
{
    for (uint32_t i = 0U; i < n; i++) {
        if (d[i] == '\n' || d[i] == '\r') {
            s_line[s_line_n] = '\0';
            if (s_line_n) on_line(s_line);
            s_line_n = 0U;
        } else if (s_line_n < sizeof s_line - 1U) s_line[s_line_n++] = (char)d[i];
    }
}

static void on_link(bool up)
{
    taskENTER_CRITICAL();
    s_st.connected = up;
    s_st.trusted = false;
    s_tail = s_head;                                          /* forget unsent data */
    taskEXIT_CRITICAL();
    s_line_n = 0U;
    s_tries = up ? s_tries : 0U;
    s_drop = false;
    s_link_t = now_ms();
    printf("[link] %s\r\n", up ? "phone connected" : "phone disconnected");
}

/* ---- task ---------------------------------------------------------------------------------------- */
static void new_code(void)
{
    uint8_t r[8] = { 0 };
    uint32_t v = 0U;
    if (bt_cmd(0x2018U, NULL, 0U, r, 8U, 500U) == 0) memcpy(&v, r, 4U);       /* the radio's random generator */
    else v = DWT->CYCCNT * 2654435761UL;
    char c[12];
    snprintf(c, sizeof c, "%06lu", (unsigned long)(v % 1000000UL));
    taskENTER_CRITICAL();
    memcpy(s_st.code, c, 7U);
    taskEXIT_CRITICAL();
}

static void tx_pump(void)
{
    uint8_t b[BT_MTU];
    while (s_head != s_tail) {
        uint32_t n = s_head - s_tail, max = bt_notify_max();
        if (n > max) n = max;
        for (uint32_t i = 0U; i < n; i++) b[i] = s_txq[(s_tail + i) % TXQ_SIZE];
        if (!bt_notify(b, n)) return;
        s_tail += n;
    }
}

static void link_task(void *arg)
{
    (void)arg;
    static const bt_io_t io = { uart_tx, uart_rx, sleep_ms, now_ms, on_link, on_data };
    bool ok = uart_init();
    bt_open(&io);
    for (uint32_t i = 0U; ok && i < 3U; i++) if ((ok = radio_boot())) break; else ok = i < 2U;
    if (ok) ok = bt_start("Paradox 2180");
    if (!ok) {
        printf("[link] Bluetooth is off: set-up failed\r\n");
        radio_power(false);
        vTaskDelete(NULL);
        return;
    }
    new_code();
    bool adv = false;
    for (;;) {
        bt_poll();
        if (s_enable != adv) {
            adv = s_enable;
            if (!adv) bt_disconnect();
            bool r = bt_advertise(adv);
            s_st.ready = adv && r;
            printf("[link] %s\r\n", s_st.ready ? "visible as \"Paradox 2180\"" : "Bluetooth off");
        }
        if (bt_connected()) {
            bool late = !s_st.trusted && now_ms() - s_link_t > TRUST_TIMEOUT_MS;
            if (bt_subscribed()) tx_pump();
            if (late || (s_drop && s_head == s_tail)) { s_drop = false; s_link_t = now_ms(); bt_disconnect(); }
        }
        sleep_ms(bt_connected() ? 3U : 10U);
    }
}

void p2180_link_init(void)
{
    s_cmdq = xQueueCreate(6, CMD_MAX);
    if (xTaskCreate(link_task, "link", LINK_TASK_STACK, NULL, LINK_TASK_PRIO, NULL) != pdPASS)
        printf("[link] task create failed\r\n");
}
