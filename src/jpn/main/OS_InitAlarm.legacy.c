#include <nitro/os_irq.h>

extern unsigned short data_021a65f0;
extern int data_021a65f4[2];
extern void func_02092f9c(int bit);

void OS_InitAlarm(void) {
    unsigned short *p = &data_021a65f0;
    if (*p != 0) {
        return;
    }
    *p = 1;
    func_02092f9c(1);
    data_021a65f4[0] = 0;
    data_021a65f4[1] = 0;
    OS_DisableIrqMask(0x10);
}
