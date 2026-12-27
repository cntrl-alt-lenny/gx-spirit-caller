#include <nitro/mi.h>

typedef struct Obj Obj;
typedef Obj Arg;
typedef struct {
    char pad[0x20];
    int value;
} Entry;

typedef struct {
    int value;
    char pad[0xc];
} Entry2;
struct Obj {
    char pad0[0x18];
    void *items;
    char pad1[0x2c];
    int sx, sy, sz;
    void (*callback)(Obj *, int);
    int (*callback2)(Obj *);
    Obj *self;
    unsigned int flags;
    char pad2[8];
    int a, b, c, d;
    unsigned int flags2;
    char pad3[0x3c];
    Entry entries[8];
    char pad4[0xc];
    Entry2 entries2[8];
    char pad5[4];
    int global8, global10;
    char pad6[0x10];
};
extern int gObject3dState[];
extern int Object3d_PrepareTextures(Arg *arg);
extern void Object3d_DrawNode(Obj *obj, int idx);
extern int Object3d_FreeResources(Obj *p);

Obj *Object3d_Activate(Obj *o) {
    int i;

    o->global8 = gObject3dState[2];
    o->global10 = gObject3dState[4];
    if (o->items != 0 && Object3d_PrepareTextures(o) == 0) {
        Fill32(0, o, 0x284);
        return 0;
    }
    o->flags = (o->flags & ~1) | 5;
    o->sx = 0x1000;
    o->sy = 0x1000;
    o->sz = 0x1000;
    o->callback = Object3d_DrawNode;
    o->callback2 = Object3d_FreeResources;
    o->self = o;
    for (i = 0; i < 8; i++) {
        o->entries[i].value = -1;
    }
    for (i = 0; i < 8; i++) {
        o->entries2[i].value = -1;
    }
    o->a = -1;
    o->b = -1;
    o->c = -1;
    o->d = 0;
    o->flags2 |= 0x20000000;
    return o;
}
