#include "../game/runtime_math.h"
#include <nitro/fx_div.h>

/* 1 / value in fixed point, from the hardware divider. */
int Fx_GetReciprocal(unsigned int value) {
    FX_InvAsync(value);
    return FX_GetDivResult();
}
