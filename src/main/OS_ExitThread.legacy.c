#include <nitro/os_irq.h>

extern char gOsThreadInfo[];
extern void OSi_ExitThread_ArgSpecified(int thread, int value);

void OS_ExitThread(void) {
    OS_DisableIrq();
    OSi_ExitThread_ArgSpecified(*(int *)(gOsThreadInfo + 4), 0);
}
