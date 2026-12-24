#include <nitro/os_irq.h>

extern void func_020933bc(void *p);
extern void OS_SetAlarm(void *alarm, unsigned long long delay, void *handler, void *arg);
extern void WcmKeepAliveAlarm(int x);

extern void *gWcmWork;

void WcmSetPhase(int a0) {
    int irq = OS_DisableIrq();
    char *base = (char *)gWcmWork;

    if (*(int *)(base + 0x2000 + 0x260) == 9 && a0 != 9) {
        func_020933bc(base + 0x22cc);
    }

    base = (char *)gWcmWork;
    if (*(int *)(base + 0x2000 + 0x260) != 0xb) {
        *(int *)(base + 0x2000 + 0x260) = a0;
    }

    if (a0 == 9) {
        base = (char *)gWcmWork;
        OS_SetAlarm(base + 0x22cc, 0x022f5341, (void *)WcmKeepAliveAlarm, 0);
    }

    OS_RestoreIrq(irq);
}
