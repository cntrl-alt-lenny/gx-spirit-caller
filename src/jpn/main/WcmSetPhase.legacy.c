#include <nitro/os_irq.h>

extern void func_020933bc(void *p);
extern void OS_SetAlarm(void *p, unsigned int magic, int zero1, void *fn, int zero2);
extern void WcmKeepAliveAlarm(void);

extern void *data_021a07ac;

void WcmSetPhase(int a0) {
    int irq = OS_DisableIrq();
    char *base = (char *)data_021a07ac;

    if (*(int *)(base + 0x2000 + 0x260) == 9 && a0 != 9) {
        func_020933bc(base + 0x22cc);
    }

    base = (char *)data_021a07ac;
    if (*(int *)(base + 0x2000 + 0x260) != 0xb) {
        *(int *)(base + 0x2000 + 0x260) = a0;
    }

    if (a0 == 9) {
        base = (char *)data_021a07ac;
        OS_SetAlarm(base + 0x22cc, 0x022f5341, 0, (void *)WcmKeepAliveAlarm, 0);
    }

    OS_RestoreIrq(irq);
}
