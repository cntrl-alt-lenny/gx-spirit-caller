#include "../game/irq_callback.h"

extern void func_02093b2c(int channel, void *a1, int a3, int flag);
extern void func_02093cd4(int channel);
extern void func_01ff8770(int channel, void *a1, void *a2, unsigned int flags);

void func_02093d44(int channel, void *a1, void *a2, int a3, IrqCallback callback, void *arg) {
    func_02093b2c(channel, a1, a3, 0);

    if (a3 == 0) {
        if (callback == 0) {
            return;
        }
        callback(arg);
        return;
    }

    func_02093cd4(channel);
    if (callback != 0) {
        func_020905f4(channel, callback, arg);
        func_01ff8770(channel, a1, a2, ((unsigned int)a3 >> 2) | 0xC4000000);
        return;
    }
    func_01ff8770(channel, a1, a2, ((unsigned int)a3 >> 2) | 0x84000000);
}
