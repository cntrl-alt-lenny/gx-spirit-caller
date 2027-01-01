#include "game/hw_registers.h"
#include "game/runtime_math.h"

typedef long long s64;

int FX_Sqrt(int x) {
    if (x > 0) {
        REG_SQRTCNT = 1;
        REG_SQRT_PARAM = (s64)x << 32;
        return FX_GetSqrtResult();
    }
    return 0;
}
