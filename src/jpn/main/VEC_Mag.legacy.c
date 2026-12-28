#include "nitro/vec.h"

typedef unsigned short u16;
typedef long long s64;

int VEC_Mag(Vec3 *v) {
    s64 s = (s64)v->x * v->x;
    s += (s64)v->y * v->y;
    s += (s64)v->z * v->z;
    *(volatile u16 *)0x040002b0 = 1;
    *(volatile s64 *)0x040002b8 = s << 2;
    while (*(volatile u16 *)0x040002b0 & 0x8000) {
    }
    return (*(volatile int *)0x040002b4 + 1) >> 1;
}
