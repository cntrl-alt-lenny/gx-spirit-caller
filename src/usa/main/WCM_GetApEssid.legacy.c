/* WCM_GetApEssid: with interrupts off, when state is 9 and f26b clear, return
 * the pointer at block + 0x214c and store halfword 0x2100 + 0x4a in *out. */
#include <nitro/os_irq.h>
#include <nitro/wcm.h>

typedef struct {
    unsigned char _pad_00[0x2100 + 0x4a];
    unsigned short h214a;
} Dummy;

void *WCM_GetApEssid(unsigned short *out) {
    unsigned char *b;
    void *r = 0;
    unsigned short v = 0;
    int irq;

    b = WCMi_GetSystemWork();
    irq = OS_DisableIrq();
    if (b != 0 && *(int *)(b + 0x2260) == 9) {
        if (b[0x2000 + 0x26b] == 0) {
            r = b + 0x214c;
            v = *(unsigned short *)(b + 0x2100 + 0x4a);
        }
    }
    OS_RestoreIrq(irq);
    if (out != 0) {
        *out = v;
    }
    return r;
}
