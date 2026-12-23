#include <nitro/os_irq.h>

extern int OS_IsRunOnEmulator(void);

int IsCommandAvailable(void) {
    int saved;
    int val;
    if (OS_IsRunOnEmulator() == 0) {
        return 1;
    }
    saved = OS_DisableIrq();
    *(volatile int *)0x04fff200 = 0x10;
    val = *(volatile int *)0x04fff200;
    OS_RestoreIrq(saved);
    return val != 0;
}
