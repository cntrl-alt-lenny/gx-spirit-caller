#include "../game/irq_callback.h"
#include <nitro/mi.h>

extern void MIi_CheckDma0SourceAddress(int channel, void *a1, int a3, int flag);
extern void MIi_DmaSetParams(int channel, void *a1, void *a2, unsigned int flags);

void MI_DmaCopy32Async(int channel, void *a1, void *a2, int a3, IrqCallback callback, void *arg) {
    MIi_CheckDma0SourceAddress(channel, a1, a3, 0);

    if (a3 == 0) {
        if (callback == 0) {
            return;
        }
        callback(arg);
        return;
    }

    MI_WaitDma(channel);
    if (callback != 0) {
        OSi_EnterDmaCallback(channel, callback, arg);
        MIi_DmaSetParams(channel, a1, a2, ((unsigned int)a3 >> 2) | 0xC4000000);
        return;
    }
    MIi_DmaSetParams(channel, a1, a2, ((unsigned int)a3 >> 2) | 0x84000000);
}
