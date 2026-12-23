#include "../game/irq_callback.h"

extern unsigned short data_021a65e0;
extern unsigned int data_021a65e4;
extern unsigned int data_021a65e8[2];
extern void func_02092f9c(int bit);
extern void func_020906cc(unsigned int mask, IrqCallback callback);
extern unsigned int func_0209053c(unsigned int mask);
extern void func_02093078(void *);

static inline void setup_timer(volatile unsigned short *control,
                               volatile unsigned short *count) {
    *control = 0;
    *count = 0;
    *control = 0xc1;
}

void func_02093110(void) {
    unsigned int counter;
    if (data_021a65e0 == 0) {
    data_021a65e0 = 1;
    func_02092f9c(0);
    counter = (unsigned int)data_021a65e8;
    *(unsigned int *)counter = 0;
    *(unsigned int *)(counter + 4) = 0;
    setup_timer((volatile unsigned short *)0x04000102,
                (volatile unsigned short *)0x04000100);
    func_020906cc(8, func_02093078);
    func_0209053c(8);
    data_021a65e4 = 0;
    }
}
