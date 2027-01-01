#include "game/hw_registers.h"
#include "game/runtime_math.h"

int FX_GetSqrtResult(void) {
    while (REG_SQRTCNT & SQRTCNT_BUSY) {
        ;
    }
    return (REG_SQRT_RESULT + 0x200) >> 10;
}
