#include "../game/irq_callback.h"
#include <nitro/mi.h>

extern void MIi_CheckDma0SourceAddress(int channel, void *a1, int a3, int flag);
extern void MIi_DmaSetParams(int ch, void *sad, void *dad, unsigned int ctrl);

void MI_DmaCopy32Async(int channel, void *src, void *dst, int size, IrqCallback callback,
    void *arg) {
    MIi_CheckDma0SourceAddress(channel, src, size, 0);
    if (size == 0) {
        if (callback == 0) {
            return;
        }
        callback(arg);
        return;
    }
    MI_WaitDma(channel);
    if (callback != 0) {
        OSi_EnterDmaCallback(channel, callback, arg);
        MIi_DmaSetParams(channel, src, dst, ((unsigned int)size >> 2) | 0xC4000000);
        return;
    }
    MIi_DmaSetParams(channel, src, dst, ((unsigned int)size >> 2) | 0x84000000);
}
