#include <nitro/fx_div.h>

extern void FX_InvAsync(unsigned int value);

/* 1 / value in fixed point, from the hardware divider. */
int Fx_GetReciprocal(unsigned int value) {
    FX_InvAsync(value);
    return FX_GetDivResult();
}
