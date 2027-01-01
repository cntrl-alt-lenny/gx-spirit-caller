#include "nitro/vec.h"
#include "game/hw_registers.h"

typedef long long s64;

void VEC_Normalize(const Vec3 *v, Vec3 *out) {
    s64 s = (s64)v->x * v->x;
    s += (s64)v->y * v->y;
    s += (s64)v->z * v->z;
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
    out->x = (scale * v->x + 0x100000000000LL) >> 45;
    out->y = (scale * v->y + 0x100000000000LL) >> 45;
    out->z = (scale * v->z + 0x100000000000LL) >> 45;
}
