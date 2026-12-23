/* WCM_GetApMacAddress: with interrupts off, when state is 9 and f26b clear, return
 * the pointer at block + 0x2144; else NULL. */
#include <nitro/os_irq.h>
#include <nitro/wcm.h>

void *WCM_GetApMacAddress(void) {
    unsigned char *b;
    void *r = 0;
    int irq;

    b = WCMi_GetSystemWork();
    irq = OS_DisableIrq();
    if (b != 0 && *(int *)(b + 0x2260) == 9) {
        if (b[0x2000 + 0x26b] == 0) {
            r = b + 0x2144;
        }
    }
    OS_RestoreIrq(irq);
    return r;
}
