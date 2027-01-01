#include "game/hw_registers.h"

int FX_GetDivResult(void) {
    while (REG_DIVCNT & DIVCNT_BUSY) {
    }
    return (int)((REG_DIV_RESULT + 0x80000) >> 20);
}
