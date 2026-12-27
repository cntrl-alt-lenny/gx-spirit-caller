#include <nitro/os_irq.h>

extern unsigned short data_021a66d0;
extern int data_021a66d4[2];
extern void func_02093084(int bit);

void OS_InitAlarm(void) {
    unsigned short *p = &data_021a66d0;
    if (*p != 0) {
        return;
    }
    *p = 1;
    func_02093084(1);
    data_021a66d4[0] = 0;
    data_021a66d4[1] = 0;
    OS_DisableIrqMask(0x10);
}
