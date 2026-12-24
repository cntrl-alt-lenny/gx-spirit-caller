#include <nnsys/g2d.h>

typedef struct { unsigned short v[4]; } Palette;
typedef struct { unsigned short first, last; int pad04, pad08; int *recs; } Seg;
typedef struct { int *cur; int dir; int active; int fc; int len; int pad14; Seg *seg; } Obj;
typedef struct { unsigned short mode; char pad2[0x5be]; Obj *anim; char pad5c4[0x70]; unsigned flags; int timer; } State;
typedef struct { char pad[8]; unsigned short value; char rest[0x2a]; } Entry;
typedef struct { char pad[4]; struct { unsigned short low:8; unsigned short high:8; } index; } Selection;
typedef struct { char pad[0xa60]; int value; } Global;
typedef struct { char pad[0x18]; int value; } Counter;
extern Palette gOv008_CursorColours;
extern State gOv008_Shop;
extern Entry data_ov008_021b2670[];
extern Selection gOv008_PackList;
extern Global data_02104e6c;
extern Counter gOv008_CopiesPage;
extern void Ov008_PulseColours(unsigned short *, const unsigned short *, int, ...);
extern void Ov008_AddSprites(int, int, int, int, int, int, int, int);
extern void Ov008_DrawPoints(int, int, int, int);
extern int Ov008_HasMorePackText(void);
/* The original passes only the object; the second parameter is unused. */
extern int NNS_G2dResetAnimCtrlState();
typedef struct { char pad[0xc]; int f_c; } state_0207e910_t;
extern int NNS_G2dSetAnimCtrlCurrentFrame(state_0207e910_t *, ...);
extern int func_0207fc20(void *, ...);
void Ov008_DrawFrame(void) {
    Palette pal = gOv008_CursorColours;
    Entry *entry;
    Ov008_PulseColours((unsigned short *)0x0500060e, pal.v, 4, 0x00600100);
    if (gOv008_Shop.mode < 6 || gOv008_Shop.mode >= 9) {
        Ov008_AddSprites(0xe3, 0xa4, 0, 0, (gOv008_Shop.flags & 1) ? 8 : 7, 2, 0x400, 0);
    }
    if (gOv008_Shop.mode < 6 || gOv008_Shop.mode >= 10) {
        Ov008_AddSprites(2, 0xa4, 0, 0, (gOv008_Shop.flags & 2) ? 1 : 0, 2, 0x400, 0);
        Ov008_AddSprites(0x2e, 0xa4, 0, 0, (gOv008_Shop.flags & 4) ? 3 : 2, 2, 0x400, 0);
        Ov008_AddSprites(0x4a, 0xa4, 0, 0, (gOv008_Shop.flags & 8) ? 5 : 4, 2, 0x400, 0);
        Ov008_AddSprites(0xd, 7, 0, 0, 0x1e, 2, 0x400, 0);
        Ov008_AddSprites(0x6c, 0xac, 0, 1, 0, 2, 0x400, 0);
        if (gOv008_Shop.timer > 0) {
            Obj *obj = gOv008_Shop.anim;
            NNS_G2dTickCellAnimation(obj, 0x1000);
            if (obj->active != 0) {
                gOv008_Shop.timer++;
            } else {
                NNS_G2dResetAnimCtrlState(obj);
                NNS_G2dSetAnimCtrlCurrentFrame((state_0207e910_t *)obj, 0);
                func_0207fc20(obj, 0);
                obj->active = 1;
                gOv008_Shop.timer = 0;
            }
        }
    }
    Ov008_AddSprites(0x81, 3, 0, 0, 0x1d, 2, 0x400, 0);
    entry = &data_ov008_021b2670[gOv008_PackList.index.low + gOv008_PackList.index.high];
    Ov008_DrawPoints(0xe4, 2, data_02104e6c.value, 0);
    if (gOv008_Shop.mode < 6 || gOv008_Shop.mode >= 10) {
        Ov008_DrawPoints(0x52, 6, entry->value, 1);
        Ov008_DrawPoints(0xd1, 0xaa, gOv008_CopiesPage.value, 0);
    }
    if (gOv008_Shop.mode < 1) return;
    if (gOv008_Shop.mode > 5) return;
    if (Ov008_HasMorePackText() != 0) {
        Ov008_AddSprites(0xe3, 0, 0, 0, (gOv008_Shop.flags & 0x400) ? 0x18 : 0x17, 2, 0x400, 0);
    }
    gOv008_Shop.flags &= ~0x400;
}




