#include "../game/background_load.h"
#include <nitro/mi.h>

typedef unsigned int u32;
typedef struct {
    u32 words[26];
} Header;

typedef struct {
    void *name;
    unsigned char mode;
    char pad5[3];
    int x;
    int y;
    int pos[3];
    u32 flags;
} Arg;



typedef struct {
    Header header;
    Arg arg;
    char pad88[8];
    GraphicsLoadRequest sub;
    char padb8[180];
    int pos[3];
    char pad178[12];
    short h184;
    char pad186;
    unsigned char active : 1;
    unsigned char rest187 : 7;
    void *w188;
    short h18c;
    char pad18e[12];
    unsigned short b0 : 1;
    unsigned short b1 : 1;
    unsigned short b2 : 1;
    unsigned short rest19a : 13;
} Obj;

extern int Script_QueueSpriteLoad(Obj *object);

int Script_ResetSprite(Obj *o, Arg *a) {
    Header save = o->header;
    short screen = o->h18c;

    Fill32(0, o, 0x19c);
    o->header = save;
    o->h18c = screen;
    o->arg = *a;
    *(struct Pos {
        int p[3];
    } *)o->pos = *(struct Pos *)a->pos;
    o->b1 = 1;
    o->b2 = 1;
    o->b0 = 1;
    o->h184 = -1;
    o->active = 0;
    if (o->h18c == 0) {
        volatile u32 *r = (volatile u32 *)0x04000000;
        u32 planes = (*r & 0x1f00) >> 8;

        *r = (*r & ~0x1f00) | ((planes | 0x10) << 8);
    } else {
        volatile u32 *r = (volatile u32 *)0x04001000;
        u32 planes = (*r & 0x1f00) >> 8;

        *r = (*r & ~0x1f00) | ((planes | 0x10) << 8);
    }
    GraphicsLoad_Init(&o->sub);
    o->sub.layer = (unsigned short)(o->h18c == 0 ? 4 : 9);
    o->sub.tileOffset = (a->flags & 4) ? -1 : a->x;
    o->sub.paletteOffset = (a->flags & 8) ? -1 : (short)a->y;
    o->sub.useExtendedPalette = (unsigned short)(a->mode == 1 ? 1 : 0);
    Script_QueueSpriteLoad(o);
    return 1;
}
