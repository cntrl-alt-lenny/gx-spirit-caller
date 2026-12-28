#include "../game/sprite_list.h"

#include <nitro/mi.h>
#include "../game/script_player.h"

typedef struct {
    int v[26];
} Prefix;

typedef struct {
    char *f0, *f4, *f8, *fc;
    unsigned char kind;
    char pad11[3];
    int f14, f18;
    int f1c, f20, f24;
    u32 flags;
} Input;


typedef struct {
    Prefix prefix;
    Input input;
    char pad94[4];
    AnimationBank *f98;
    CellBank *f9c;
    CellAnimation *arr[24];
    void *out[2];
    char pad108[0x60];
    u32 mask;
    int triple[3];
    char pad178[0xc];
    short h184;
    unsigned char b186;
    unsigned char active : 1;
    unsigned char rest : 7;
    void *f188;
    short screen;
    char pad18e[0xc];
    unsigned short bit0 : 1, bit1 : 1, bit2 : 1, rest19a : 13;
} Obj;

typedef struct {
    unsigned int low : 8, layers : 5, high : 19;
} Display;

extern Script *Script_GetCurrent(void);
extern int Script_SetAnimationMask(Obj *object, int index, int on);

int Script_LoadAnimatedSprite(Obj *o, Input *in, int idx) {
    Prefix saved;
    SpriteFiles req;
    short screen;
    Obj *other;

    saved = o->prefix;
    screen = o->screen;
    Fill32(0, o, 0x19c);
    o->prefix = saved;
    o->screen = screen;
    o->input = *in;
    *(struct Triple {
        int a, b, c;
    } *)o->triple = *(struct Triple *)& in->f1c;
    o->bit2 = 0;
    o->bit1 = 1;
    o->bit0 = 1;
    o->h184 = -1;
    o->active = 0;
    if (o->screen == 0) {
        u32 planes = (*(volatile u32 *)0x04000000 & 0x1f00) >> 8;

        *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | ((planes | 0x10) <<
            8);
    } else {
        u32 planes = (*(volatile u32 *)0x04001000 & 0x1f00) >> 8;

        *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | ((planes | 0x10) <<
            8);
    }
    req.ncer = in->f8;
    req.nanr = in->fc;
    if (in->flags & 2) {
        req.ncgr = 0;
        req.nclr = 0;
    } else {
        req.ncgr = in->f0;
        req.nclr = in->f4;
    }
    if (idx >= 0) {
        other = Script_FindObject(Script_GetCurrent(), 5, idx);
        o->f98 = other->f98;
        o->f9c = other->f9c;
        CellAnimation_CreateAll(o->f98, o->f9c, o->arr);
    } else {
        SpriteSet_Load(&o->f98, &o->f9c, o->arr, in->f14, in->f18, o->screen == 0 ? 1 : 2, &req,
            in->flags & 1, in->kind == 1 ? 0x200 : 0x20, o->out);
    }
    Script_SetAnimationMask(o, -1, 1);
    return 1;
}
