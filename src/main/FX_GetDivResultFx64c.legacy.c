/* FX_GetDivResultFx64c: wait for the divider and read its 64-bit result. */
#include "game/hw_registers.h"
#include "game/runtime_math.h"

long long FX_GetDivResultFx64c(void) {
    while (REG_DIVCNT & DIVCNT_BUSY) {
    }
    return REG_DIV_RESULT;
}
