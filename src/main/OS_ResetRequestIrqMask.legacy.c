#include "game/hw_registers.h"

unsigned int OS_ResetRequestIrqMask(unsigned int value) {
    volatile unsigned short *ime = &REG_IME;
    volatile unsigned int *reg = &REG_IF;
    unsigned short saved_ime = *ime;
    unsigned int old;
    *ime = 0;
    old = *reg;
    *reg = value;
    *ime;
    *ime = saved_ime;
    return old;
}
