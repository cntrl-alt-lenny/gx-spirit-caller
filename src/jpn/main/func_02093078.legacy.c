#include "../game/irq_callback.h"

/* Tick count shared between this timer interrupt handler and normal code. */
extern volatile unsigned long long data_021a65e8;
extern int data_021a65e4;

void func_02093078(void *unused) {
    data_021a65e8++;
    if (data_021a65e4) {
        *(volatile unsigned short *)0x04000102 = 0;
        *(volatile unsigned short *)0x04000100 = 0;
        *(volatile unsigned short *)0x04000102 = 0xc1;
        data_021a65e4 = 0;
    }
    func_020905a8(0, func_02093078, 0);
}
