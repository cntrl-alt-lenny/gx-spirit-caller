/* Fx_Divide: numerator / denominator in fixed point. The divider of the DS does the work. */
#include "../game/runtime_math.h"
#include <nitro/fx_div.h>

int Fx_Divide(int numerator, int denominator) {
    FX_DivAsync(numerator, denominator);
    return FX_GetDivResult();
}
