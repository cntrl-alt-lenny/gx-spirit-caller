#include "game/hw_registers.h"

unsigned int OS_DisableIrqMask(unsigned int mask) {
    unsigned short ime = REG_IME;
    unsigned int old;
    REG_IME = 0;
    old = REG_IE;
    REG_IE = old & ~mask;
    REG_IME;
    REG_IME = ime;
    return old;
}
