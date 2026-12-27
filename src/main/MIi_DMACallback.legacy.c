#include <nitro/os_irq.h>

typedef unsigned int u32;
typedef struct {
    int flag;
    int field4;
    int field8;
    int fieldc;
    void (*callback)(void *);
    void *arg;
    u32 mode;
    void (*irq)(void);
} State;

extern State data_021a6710;

void MIi_DMACallback(void *unused) {
    void (*callback)(void *);
    void *arg;

    OS_DisableIrqMask(0x200000);
    *(volatile u32 *)0x04000600 = (data_021a6710.mode << 30) | (*(volatile u32 *)0x04000600 &
        ~0xc0000000u);
    OS_SetIrqFunction(0x200000, data_021a6710.irq);
    data_021a6710.flag = 0;
    callback = data_021a6710.callback;
    arg = data_021a6710.arg;
    if (callback != 0) {
        callback(arg);
    }
}
