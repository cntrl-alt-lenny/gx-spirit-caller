/* WCM_ClearApList: with interrupts off, clear the table at data_021a088c +
 * 0x2270 (size at +0x2274) when present. */
#include <nitro/mi.h>
#include <nitro/os_irq.h>
#include <nitro/wcm.h>

typedef struct {
    unsigned char _pad_00[0x2270];
    void *table;
    int size;
} Block;

void WCM_ClearApList(void) {
    int irq;
    Block *b;

    irq = OS_DisableIrq();
    b = WCMi_GetSystemWork();
    if (b == 0) {
        OS_RestoreIrq(irq);
        return;
    }
    if (b->table != 0 && b->size > 0) {
        MI_CpuFill8(b->table, 0, b->size);
    }
    OS_RestoreIrq(irq);
}
