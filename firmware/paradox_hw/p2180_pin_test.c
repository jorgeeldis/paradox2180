#include "p2180_pin_test.h"
#include "cy_pdl.h"
#include "FreeRTOS.h"
#include "task.h"
#include <stdio.h>

/* Each pin is driven high then low (push-pull) and read back by the chip.
 * Nothing may be connected to these pins, and don't probe them while this
 * runs. P17_0/P17_1 = J10 SCL/SDA (original display I2C), P16_0/P16_1 =
 * J14 pins for the replacement display I2C, P16_3 = new flashlight pin. */
typedef struct { GPIO_PRT_Type *prt; uint32_t pin; const char *name; } pin_t;

static const pin_t k_pins[] = {
    { GPIO_PRT17, 0U, "P17_0 (J10 SCL, original)" },
    { GPIO_PRT17, 1U, "P17_1 (J10 SDA, original)" },
    { GPIO_PRT16, 0U, "P16_0 (new display SCL)"   },
    { GPIO_PRT16, 1U, "P16_1 (new display SDA)"   },
    { GPIO_PRT16, 3U, "P16_3 (new flashlight)"    },
};

static bool check(const pin_t *p)
{
    Cy_GPIO_Pin_FastInit(p->prt, p->pin, CY_GPIO_DM_STRONG, 1U, HSIOM_SEL_GPIO);
    vTaskDelay(pdMS_TO_TICKS(20));
    uint32_t hi = Cy_GPIO_Read(p->prt, p->pin);
    Cy_GPIO_Write(p->prt, p->pin, 0U);
    vTaskDelay(pdMS_TO_TICKS(20));
    uint32_t lo = Cy_GPIO_Read(p->prt, p->pin);
    /* Leave it floating again. */
    Cy_GPIO_Pin_FastInit(p->prt, p->pin, CY_GPIO_DM_HIGHZ, 0U, HSIOM_SEL_GPIO);
    bool ok = (hi == 1U) && (lo == 0U);
    printf("[p2180 pintest] %-28s set 1 -> reads %lu, set 0 -> reads %lu   %s\r\n",
           p->name, (unsigned long) hi, (unsigned long) lo, ok ? "PASS" : "FAIL");
    return ok;
}

void p2180_pin_test(void)
{
    printf("\r\n[p2180 pintest] pin self-test (screen unplugged, nothing on J14, no probes)\r\n");
    for (;;)
    {
        uint32_t fails = 0U;
        for (size_t i = 0U; i < sizeof k_pins / sizeof k_pins[0]; i++)
        {
            if (!check(&k_pins[i])) { fails++; }
        }
        printf("[p2180 pintest] %lu of %u pins failed\r\n\r\n", (unsigned long) fails,
               (unsigned) (sizeof k_pins / sizeof k_pins[0]));
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}
