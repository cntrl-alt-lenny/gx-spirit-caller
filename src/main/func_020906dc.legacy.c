/* func_020906dc: set the callback for a DMA interrupt and switch that interrupt on. After the callback it
 * goes back to what it was before this call. */
#include "game/irq_callback.h"

extern unsigned int func_02090624(unsigned int mask);

void func_020906dc(int channel, IrqCallback callback, void *arg) {
    unsigned int mask = 1 << (channel + 8);
    data_021a6354[channel].callback = callback;
    data_021a6354[channel].arg = arg;
    data_021a6354[channel].enabled = func_02090624(mask) & mask;
}
