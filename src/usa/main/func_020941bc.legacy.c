#include "../game/irq_callback.h"

typedef unsigned int u32;
typedef struct {
    int flag;
    int channel;
    int source;
    u32 remaining;
} State;
extern State data_021a6630;
extern void func_02094148(void *unused);
extern void func_01ff8770(int ch, int sad, int dad, int ctrl);
extern unsigned int func_020904c0(unsigned int value);

void func_020941bc(void) {
    int source;
    u32 size;
    size = data_021a6630.remaining;
    if (size == 0) return;
    if (size >= 0x1d8) size = 0x1d8;
    source = data_021a6630.source;
    data_021a6630.remaining -= size;
    data_021a6630.source = source + size;
    if (data_021a6630.remaining == 0) {
        func_020905f4(data_021a6630.channel, func_02094148, 0);
        func_01ff8770(data_021a6630.channel, source, 0x04000400, 0xc4400000 | (size >> 2));
        func_020904c0(0x200000);
    } else {
        func_01ff8770(data_021a6630.channel, source, 0x04000400, 0x84400000 | (size >> 2));
        func_020904c0(0x200000);
    }
}


