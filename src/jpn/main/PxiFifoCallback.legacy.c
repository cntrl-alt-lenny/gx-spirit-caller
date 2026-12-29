#include "../game/pxi_callbacks.h"
#include "../game/sound_commands.h"
#include <nitro/os_irq.h>

void PxiFifoCallback(int slot, unsigned int data, int error) {
    int saved = OS_DisableIrq();
    SNDi_CallAlarmHandler(data);
    OS_RestoreIrq(saved);
}
