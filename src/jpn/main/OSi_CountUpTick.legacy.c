#include "../game/irq_callback.h"

/* Tick count shared between this timer interrupt handler and normal code. */
extern volatile unsigned long long data_021a65e8;
extern int data_021a65e4;

void OSi_CountUpTick(void *unused) {
    data_021a65e8++;
    if (data_021a65e4) {
        *(volatile unsigned short *)0x04000102 = 0;
        *(volatile unsigned short *)0x04000100 = 0;
        *(volatile unsigned short *)0x04000102 = 0xc1;
        data_021a65e4 = 0;
    }
    OSi_EnterTimerCallback(0, OSi_CountUpTick, 0);
}
