#include "../game/irq_callback.h"
#include <nitro/os_irq.h>

typedef unsigned int u32;
typedef struct {
    int flag;
    int channel;
    int source;
    u32 remaining;
} State;

extern State gMiGxCommandState;
extern void MIi_DMACallback(void *unused);
extern void MIi_DmaSetParams(int ch, int sad, int dad, int ctrl);

void MIi_FIFOCallback(void) {
    int source;
    u32 size;

    size = gMiGxCommandState.remaining;
    if (size == 0) {
        return;
    }
    if (size >= 0x1d8) {
        size = 0x1d8;
    }
    source = gMiGxCommandState.source;
    gMiGxCommandState.remaining -= size;
    gMiGxCommandState.source = source + size;
    if (gMiGxCommandState.remaining == 0) {
        OSi_EnterDmaCallback(gMiGxCommandState.channel, MIi_DMACallback, 0);
        MIi_DmaSetParams(gMiGxCommandState.channel, source, 0x04000400, 0xc4400000 | (size >> 2));
        OS_ResetRequestIrqMask(0x200000);
    } else {
        MIi_DmaSetParams(gMiGxCommandState.channel, source, 0x04000400, 0x84400000 | (size >> 2));
        OS_ResetRequestIrqMask(0x200000);
    }
}
