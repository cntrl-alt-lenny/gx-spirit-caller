#include <nitro/os_irq.h>

typedef int OSIntrMode;
extern void OS_SleepThread(void *p);

void OS_JoinThread(char *self) {
    OSIntrMode old = OS_DisableIrq();

    if (*(int *)(self + 0x64) != 2) {
        OS_SleepThread(self + 0x9c);
    }
    OS_RestoreIrq(old);
}
