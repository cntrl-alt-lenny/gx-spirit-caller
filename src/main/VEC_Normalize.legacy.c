#include "nitro/vec.h"

typedef unsigned short u16;
typedef long long s64;

void VEC_Normalize(const Vec3 *v, Vec3 *out) {
    s64 s = (s64)v->x * v->x;
    s += (s64)v->y * v->y;
    s += (s64)v->z * v->z;
    s64 scale;
    int root;
    *(volatile u16 *)0x04000280 = 2;
    *(volatile s64 *)0x04000290 = 0x100000000000000LL;
    *(volatile s64 *)0x04000298 = s;
    *(volatile u16 *)0x040002b0 = 1;
    *(volatile s64 *)0x040002b8 = s << 2;
    while (*(volatile u16 *)0x040002b0 & 0x8000) {}
    root = *(volatile int *)0x040002b4;
    while (*(volatile u16 *)0x04000280 & 0x8000) {}
    scale = *(volatile s64 *)0x040002a0 * root;
    out->x = (scale * v->x + 0x100000000000LL) >> 45;
    out->y = (scale * v->y + 0x100000000000LL) >> 45;
    out->z = (scale * v->z + 0x100000000000LL) >> 45;
}
