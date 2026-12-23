#include "../game/irq_callback.h"

extern void func_02093cd4(int);
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int);
extern void func_01ff86c4(int, int, int, int);
void func_02093dec(int channel, int destination, int value, unsigned int size, IrqCallback callback, void *arg) {
    int saved;
    if (!size) { if (callback) callback(arg); return; }
    func_02093cd4(channel);
    if (callback) {
        func_020905f4(channel, callback, arg);
        saved = OS_DisableIrq();
        *(volatile int *)(0x04000000 + channel * 4 + 0xe0) = value;
        func_01ff86c4(channel, 0x040000e0 + channel * 4, destination, (size >> 2) | 0xc5000000);
        OS_RestoreIrq(saved);
    } else {
        saved = OS_DisableIrq();
        *(volatile int *)(0x04000000 + channel * 4 + 0xe0) = value;
        func_01ff86c4(channel, 0x040000e0 + channel * 4, destination, (size >> 2) | 0x85000000);
        OS_RestoreIrq(saved);
    }
}
