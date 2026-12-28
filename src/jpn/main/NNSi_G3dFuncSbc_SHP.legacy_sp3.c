#include "../game/library_objects.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Arg {
    char pad[8];
    int off;
    int len;
} Arg;
extern void (*gG3dShapeFuncs[])(G3dRenderState *, int, Arg *, u32);

void NNSi_G3dFuncSbc_SHP(G3dRenderState *c, int unused) {
    if (!(c->flags & 0x200) && (c->flags & 1) && !(c->flags & 2)) {
        u8 *res = c->unkdc;
        u32 index = c->pc[1];
        u8 *entry = res + *(u16 *)(res + 6);
        Arg *arg = (Arg *)(res + *(u32 *)(entry + *(u16 *)entry * index + 4));

        gG3dShapeFuncs[*(u16 *)arg](c, unused, arg, index);
    }
    c->pc += 2;
}
