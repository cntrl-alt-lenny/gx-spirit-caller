#include "../game/irq_callback.h"
#include <nitro/mi.h>

typedef unsigned int u32;
typedef void (*Callback)(void *);
struct State {
    volatile int flag; /* cleared by MIi_DMAFastCallback from the DMA interrupt */
    int channel;
    int field8;
    int fieldc;
    Callback callback;
    void *arg;
};
extern struct State data_021a6630;
extern void MIi_CheckAnotherAutoDMA(int channel, unsigned int mode);
extern void MIi_CheckDma0SourceAddress(int channel, int source, u32 size, int direction);
extern void MIi_DMAFastCallback(void *unused);
extern void MIi_DmaSetParams(int ch, int sad, int dad, int ctrl);

void MI_SendGXCommandAsyncFast(int channel, int source, u32 size, Callback callback, void *arg) {
    if (size == 0) {
        if (callback == 0) {
            return;
        }
        callback(arg);
        return;
    }
    while (data_021a6630.flag != 0) {
    }
    data_021a6630.flag = 1;
    data_021a6630.channel = channel;
    data_021a6630.callback = callback;
    data_021a6630.arg = arg;
    MIi_CheckAnotherAutoDMA(channel, 0x38000000);
    MIi_CheckDma0SourceAddress(channel, source, size, 0);
    MI_WaitDma(channel);
    OSi_EnterDmaCallback(channel, MIi_DMAFastCallback, 0);
    MIi_DmaSetParams(channel, source, 0x04000400, 0xfc400000 | (size >> 2));
}
