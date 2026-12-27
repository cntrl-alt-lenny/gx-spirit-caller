#include "../game/irq_callback.h"
#include <nitro/os_irq.h>

extern unsigned char data_027e0000[]; /* the start of the DTCM; interrupt flags at +0x3ff8 */
extern unsigned short data_021023c0[]; /* slot → bit-shift table */
void OSi_PostIrqEvent(int idx) {
    int mask = 1 << data_021023c0[idx];
    IrqCallback callback = data_021a6274[idx].callback;

    data_021a6274[idx].callback = 0;
    if (callback != 0) {
        callback(data_021a6274[idx].arg);
    }
    *(unsigned int *)((unsigned int)data_027e0000 + 0x3ff8) |= mask;
    if (data_021a6274[idx].enabled != 0) {
        return;
    }
    OS_DisableIrqMask(mask);
}
