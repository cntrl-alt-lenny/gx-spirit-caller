#include "nitro/vec.h"
#include "game/hw_registers.h"

typedef long long s64;

int VEC_Mag(Vec3 *v) {
    s64 s = (s64)v->x * v->x;
    s += (s64)v->y * v->y;
    s += (s64)v->z * v->z;
    REG_SQRTCNT = 1;
    REG_SQRT_PARAM = s << 2;
    while (REG_SQRTCNT & SQRTCNT_BUSY) {
    }
    return ((int)REG_SQRT_RESULT + 1) >> 1;
}
