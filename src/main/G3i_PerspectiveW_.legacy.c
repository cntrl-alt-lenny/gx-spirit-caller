#include "game/display_load.h"
#include "game/hw_registers.h"
#include "game/runtime_math.h"
#include <nitro/fx_div.h>

typedef long long s64;
typedef unsigned long long u64;
extern s64 _ll_sdiv(s64 numerator, s64 denominator);

void G3i_PerspectiveW_(int a, int b, int aspect, int nearz, int farz, int scale, int load,
    int *out) {
    int cot, x, y, z;
    s64 q;
    int *port;
    int nf;

    cot = Fx_Divide(b, a);
    if (scale != 0x1000) {
        cot = (cot * scale) / 0x1000;
    }
    REG_DIV_NUMER = (u64)(unsigned int)cot << 32;
    REG_DIV_DENOM = (unsigned int)aspect;
    if (load) {
        REG_MTX_MODE = 0;
        port = (int *)REG_ADDR_MTX_LOAD_4X4;
    }
    if (out) {
        out[1] = 0;
        out[2] = 0;
        out[3] = 0;
        out[4] = 0;
        out[6] = 0;
        out[7] = 0;
        out[8] = 0;
        out[9] = 0;
        out[11] = -scale;
        out[12] = 0;
        out[13] = 0;
        out[15] = 0;
    }
    x = FX_GetDivResult();
    REG_DIV_NUMER = 0x100000000000ULL;
    REG_DIV_DENOM = (unsigned int)(nearz - farz);
    if (load) {
        *port = x;
        *port = 0;
        *port = 0;
        *port = 0;
        *port = 0;
        *port = cot;
        *port = 0;
        *port = 0;
        *port = 0;
        *port = 0;
    }
    if (out) {
        out[0] = x;
        out[5] = cot;
    }
    q = FX_GetDivResultFx64c();
    if (scale != 0x1000) {
        q = _ll_sdiv(q * scale, 0x1000);
    }
    nf = (int)(((s64)(nearz << 1) * farz + 0x800) >> 12);
    y = (q * (farz + nearz) + 0x80000000LL) >> 32;
    z = (q * nf + 0x80000000LL) >> 32;
    if (load) {
        *port = y;
        *port = -scale;
        *port = 0;
        *port = 0;
        *port = z;
        *port = 0;
    }
    if (out) {
        out[10] = y;
        out[14] = z;
    }
}
