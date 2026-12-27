#include "../game/irq_callback.h"
#include <nitro/mi.h>
#include <nitro/os_irq.h>

extern void MIi_DmaSetParams_noInt(int ch, int sad, int dad, int ctrl);

void MI_DmaFill32Async(int channel, int destination, int value, unsigned int size,
    IrqCallback callback, void *arg) {
    int saved;

    if (!size) {
        if (callback) {
            callback(arg);
        }
        return;
    }
    MI_WaitDma(channel);
    if (callback) {
        OSi_EnterDmaCallback(channel, callback, arg);
        saved = OS_DisableIrq();
        *(volatile int *)(0x04000000 + channel * 4 + 0xe0) = value;
        MIi_DmaSetParams_noInt(channel, 0x040000e0 + channel * 4, destination, (size >> 2) |
            0xc5000000);
        OS_RestoreIrq(saved);
    } else {
        saved = OS_DisableIrq();
        *(volatile int *)(0x04000000 + channel * 4 + 0xe0) = value;
        MIi_DmaSetParams_noInt(channel, 0x040000e0 + channel * 4, destination, (size >> 2) |
            0x85000000);
        OS_RestoreIrq(saved);
    }
}
