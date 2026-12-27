#include "../game/irq_callback.h"
#include <nitro/os_irq.h>

typedef unsigned int u32;
typedef struct {
    int flag;
    int channel;
    int source;
    u32 remaining;
} State;

extern State data_021a6630;
extern void MIi_DMACallback(void *unused);
extern void MIi_DmaSetParams(int ch, int sad, int dad, int ctrl);

void MIi_FIFOCallback(void) {
    int source;
    u32 size;

    size = data_021a6630.remaining;
    if (size == 0) {
        return;
    }
    if (size >= 0x1d8) {
        size = 0x1d8;
    }
    source = data_021a6630.source;
    data_021a6630.remaining -= size;
    data_021a6630.source = source + size;
    if (data_021a6630.remaining == 0) {
        OSi_EnterDmaCallback(data_021a6630.channel, MIi_DMACallback, 0);
        MIi_DmaSetParams(data_021a6630.channel, source, 0x04000400, 0xc4400000 | (size >> 2));
        OS_ResetRequestIrqMask(0x200000);
    } else {
        MIi_DmaSetParams(data_021a6630.channel, source, 0x04000400, 0x84400000 | (size >> 2));
        OS_ResetRequestIrqMask(0x200000);
    }
}
