#include <nitro/mi.h>

typedef unsigned int u32;
typedef struct {
    int f0, f4;
    short next, f0a;
} Node;

extern Node *SpriteList_Add(int engine, int order);
extern int data_020c6818[][2];
extern int data_020c681c[][2];

typedef struct {
    char pad0[0x6c];
    unsigned char mode, size;
    char pad6e[2];
    unsigned int tile, priority;
    char pad78[0x14];
    short offset;
    char pad8e[0xde];
    int x, y;
    char pad174[0x18];
    short screen, palette, slot;
    char pad192[8];
    unsigned short b0 : 1, b1 : 1, b2 : 1, b3 : 1, rest : 12;
} Obj;

typedef struct {
    u32 attr01;
    unsigned short attr2;
} Sprite;

static inline void pack(Sprite *s, int x, int y, int palette, int mode, u32 size, int shape,
    int tile, int priority) {
    if (mode == 3) {
        s->attr01 = (((size & 12) << 12) | (size << 30)) | ((y & 255) | (mode << 10)) | ((x &
            511) << 16);
    } else {
        s->attr01 = (((size & 12) << 12) | (size << 30)) | (((y & 255) | (shape << 13)) | (mode <<
            10)) | ((x & 511) << 16);
    }
    s->attr2 = tile | (palette << 10) | (priority << 12);
}

int Script_AddSprite(Obj *o) {
    Sprite s;
    int offset;
    int size = o->size;
    int priority;
    Node *dst;

    if (o->offset != 0) {
        offset = o->mode == 1 ? 1 : 2;
        offset = (data_020c6818[size][0] >> 3) * (data_020c681c[size][0] >> 3) * o->offset >>
            offset;
    } else {
        offset = 0;
    }
    priority = o->mode == 1 ? o->priority >> 9 : o->priority >> 5;
    pack(&s, (o->x >> 4) - (data_020c6818[size][0] >> 1), (o->y >> 4) - (data_020c681c[size][0] >>
        1), o->palette, o->b3 ? 1 : 0, size, o->mode, offset + (o->tile >> 7), priority);
    if (o->screen == 0) {
        dst = SpriteList_Add(1, o->slot);
    } else {
        dst = SpriteList_Add(2, o->slot);
    }
    MIi_CpuCopy16((int) &s, (int)dst, 6);
    return 1;
}
