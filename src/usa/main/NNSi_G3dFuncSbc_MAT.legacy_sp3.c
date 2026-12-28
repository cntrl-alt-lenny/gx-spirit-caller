#include "../game/library_objects.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern void (*gG3dMaterialFuncs[])(G3dRenderState *, int, u8 *, int);

void NNSi_G3dFuncSbc_MAT(G3dRenderState *o, int arg) {
    u32 flags = o->flags;
    if (!(flags & 0x200)) {
        int id = o->pc[1];
        if ((flags & 1) || !(flags & 8) || id != o->material) {
            u8 *data = o->materials;
            u8 *base = data + 4;
            u32 off = *(u16 *)(data + 0xa);
            u8 *entry = base + off;
            u32 stride = *(u16 *)entry;
            u32 target = *(u32 *)(entry + stride * id + 4);
            u8 *p = data + target;
            gG3dMaterialFuncs[*(u16 *)p](o, arg, p, id);
        }
    }
    o->pc += 2;
}
