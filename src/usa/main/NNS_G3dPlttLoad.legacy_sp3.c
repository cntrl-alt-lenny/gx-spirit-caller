#include <nitro/gx_load.h>

typedef unsigned short u16;
typedef unsigned int u32;
struct Obj {
    char pad[0x2c];
    u32 f2c;
    u16 f30;
    u16 f32;
    u32 f34;
    int f38;
};

void NNS_G3dPlttLoad(struct Obj *o, int flag) {
    if (flag != 0) {
        GX_BeginLoadTexPltt();
    }
    GX_LoadTexPltt((char *)o + o->f38, (o->f2c & 0xffff) * 8, o->f30 * 8);
    o->f32 |= 1;
    if (flag != 0) {
        GX_EndLoadTexPltt();
    }
}
