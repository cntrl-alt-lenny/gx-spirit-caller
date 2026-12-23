/* func_02090690: set the callback for a timer interrupt and switch that interrupt on. It stays on.
 * `timer` is the SDK's u32, an unsigned long: with int or unsigned int the "+ 4" is not folded into the address. */
#include "game/irq_callback.h"

extern unsigned int func_02090624(unsigned int mask);

void func_02090690(unsigned long timer, IrqCallback callback, void *arg) {
    unsigned int mask = 1 << (timer + 3);
    data_021a6354[timer + 4].callback = callback;
    data_021a6354[timer + 4].arg = arg;
    func_02090624(mask);
    data_021a6354[timer + 4].enabled = 1;
}
