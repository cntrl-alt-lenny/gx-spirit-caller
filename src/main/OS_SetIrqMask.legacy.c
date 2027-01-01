#include "game/hw_registers.h"

unsigned int OS_SetIrqMask(unsigned int value) {
    volatile unsigned short *ime = &REG_IME;
    volatile unsigned int *ie = &REG_IE;
    unsigned short saved_ime = *ime;
    unsigned int old_ie;
    *ime = 0;
    old_ie = *ie;
    *ie = value;
    *ime;
    *ime = saved_ime;
    return old_ie;
}
