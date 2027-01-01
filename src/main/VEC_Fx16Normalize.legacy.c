#include "game/hw_registers.h"

typedef long long s64;

void VEC_Fx16Normalize(short *v, short *out) {
    s64 s = (s64)(v[0] * v[0]);
    s += (s64)(v[1] * v[1]);
    s += (s64)(v[2] * v[2]);
    s64 scale;
    int root;
    REG_DIVCNT = 2;
    REG_DIV_NUMER = 0x100000000000000LL;
    REG_DIV_DENOM = s;
    REG_SQRTCNT = 1;
    REG_SQRT_PARAM = s << 2;
    while (REG_SQRTCNT & SQRTCNT_BUSY) {}
    root = REG_SQRT_RESULT;
    while (REG_DIVCNT & DIVCNT_BUSY) {}
    scale = REG_DIV_RESULT * root;
    out[0] = (scale * v[0] + 0x100000000000LL) >> 45;
    out[1] = (scale * v[1] + 0x100000000000LL) >> 45;
    out[2] = (scale * v[2] + 0x100000000000LL) >> 45;
}
