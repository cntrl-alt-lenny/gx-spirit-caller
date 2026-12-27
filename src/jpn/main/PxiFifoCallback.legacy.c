#include <nitro/os_irq.h>

extern void SNDi_CallAlarmHandler(void *code);

void PxiFifoCallback(int dummy, void *arg1) {
    int saved = OS_DisableIrq();
    SNDi_CallAlarmHandler(arg1);
    OS_RestoreIrq(saved);
}
