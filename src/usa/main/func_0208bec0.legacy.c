/* func_0208bec0: numerator / denominator in fixed point. The divider of the DS does the work. */
#include <nitro/fx_div.h>

int func_0208bec0(int numerator, int denominator) {
    FX_DivAsync(numerator, denominator);
    return FX_GetDivResult();
}
