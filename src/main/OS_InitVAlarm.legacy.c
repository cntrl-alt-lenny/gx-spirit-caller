#include <nitro/os_irq.h>

extern unsigned short data_021a66dc;
extern unsigned long long data_021a66e8;
extern int data_021a66e4, data_021a66e0;

void OS_InitVAlarm(void) {
    if (data_021a66dc) {
        return;
    }
    data_021a66dc = 1;
    data_021a66e8 = 0;
    OS_DisableIrqMask(4);
    data_021a66e4 = 0;
    data_021a66e0 = 0;
}
