#include "game/hw_registers.h"
#include "game/runtime_math.h"

void FX_InvAsync(unsigned int x) {
    REG_DIVCNT = 1;
    REG_DIV_NUMER = 0x100000000000ULL;
    REG_DIV_DENOM = x;
}
