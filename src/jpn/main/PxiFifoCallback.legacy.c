#include <nitro/os_irq.h>

extern void SNDi_CallAlarmHandler(int code);

void PxiFifoCallback(int slot, unsigned int data, int error) {
    int saved = OS_DisableIrq();
    SNDi_CallAlarmHandler(data);
    OS_RestoreIrq(saved);
}
