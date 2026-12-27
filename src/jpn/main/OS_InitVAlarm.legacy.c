#include <nitro/os_irq.h>

extern unsigned short data_021a65fc;
extern unsigned long long data_021a6608;
extern int data_021a6604, data_021a6600;

void OS_InitVAlarm(void) {
    if (data_021a65fc) {
        return;
    }
    data_021a65fc = 1;
    data_021a6608 = 0;
    OS_DisableIrqMask(4);
    data_021a6604 = 0;
    data_021a6600 = 0;
}
