#include <nnsys/g2d.h>

typedef struct { unsigned short v[4]; } Palette;
typedef struct { unsigned short first, last; int pad04, pad08; int *recs; } Seg;
typedef struct { int *cur; int dir; int active; int fc; int len; int pad14; Seg *seg; } Obj;
typedef struct { unsigned short mode; char pad2[0x5be]; Obj *anim; char pad5c4[0x70]; unsigned flags; int timer; } State;
typedef struct { char pad[8]; unsigned short value; char rest[0x2a]; } Entry;
typedef struct { char pad[4]; struct { unsigned short low:8; unsigned short high:8; } index; } Selection;
typedef struct { char pad[0xa60]; int value; } Global;
typedef struct { char pad[0x18]; int value; } Counter;
extern Palette data_ov008_021b2294;
extern State data_ov008_021b2660;
extern Entry data_ov008_021b2670[];
extern Selection data_ov008_021b2ca0;
extern Global data_02104e6c;
extern Counter data_ov008_021b2ca8;
extern void func_ov008_021aaf28(unsigned short *, const unsigned short *, int, ...);
extern void func_ov008_021ab3a4(int, int, int, int, int, int, int, int);
extern void func_ov008_021abb10(int, int, int, int);
extern int func_ov008_021b1dbc(void);
/* The original passes only the object; the second parameter is unused. */
extern int NNS_G2dResetAnimCtrlState();
typedef struct { char pad[0xc]; int f_c; } state_0207e910_t;
extern int NNS_G2dSetAnimCtrlCurrentFrame(state_0207e910_t *, ...);
extern int func_0207fc20(void *, ...);
void func_ov008_021abbfc(void) {
    Palette pal = data_ov008_021b2294;
    Entry *entry;
    func_ov008_021aaf28((unsigned short *)0x0500060e, pal.v, 4, 0x00600100);
    if (data_ov008_021b2660.mode < 6 || data_ov008_021b2660.mode >= 9) {
        func_ov008_021ab3a4(0xe3, 0xa4, 0, 0, (data_ov008_021b2660.flags & 1) ? 8 : 7, 2, 0x400, 0);
    }
    if (data_ov008_021b2660.mode < 6 || data_ov008_021b2660.mode >= 10) {
        func_ov008_021ab3a4(2, 0xa4, 0, 0, (data_ov008_021b2660.flags & 2) ? 1 : 0, 2, 0x400, 0);
        func_ov008_021ab3a4(0x2e, 0xa4, 0, 0, (data_ov008_021b2660.flags & 4) ? 3 : 2, 2, 0x400, 0);
        func_ov008_021ab3a4(0x4a, 0xa4, 0, 0, (data_ov008_021b2660.flags & 8) ? 5 : 4, 2, 0x400, 0);
        func_ov008_021ab3a4(0xd, 7, 0, 0, 0x1e, 2, 0x400, 0);
        func_ov008_021ab3a4(0x6c, 0xac, 0, 1, 0, 2, 0x400, 0);
        if (data_ov008_021b2660.timer > 0) {
            Obj *obj = data_ov008_021b2660.anim;
            NNS_G2dTickCellAnimation(obj, 0x1000);
            if (obj->active != 0) {
                data_ov008_021b2660.timer++;
            } else {
                NNS_G2dResetAnimCtrlState(obj);
                NNS_G2dSetAnimCtrlCurrentFrame((state_0207e910_t *)obj, 0);
                func_0207fc20(obj, 0);
                obj->active = 1;
                data_ov008_021b2660.timer = 0;
            }
        }
    }
    func_ov008_021ab3a4(0x81, 3, 0, 0, 0x1d, 2, 0x400, 0);
    entry = &data_ov008_021b2670[data_ov008_021b2ca0.index.low + data_ov008_021b2ca0.index.high];
    func_ov008_021abb10(0xe4, 2, data_02104e6c.value, 0);
    if (data_ov008_021b2660.mode < 6 || data_ov008_021b2660.mode >= 10) {
        func_ov008_021abb10(0x52, 6, entry->value, 1);
        func_ov008_021abb10(0xd1, 0xaa, data_ov008_021b2ca8.value, 0);
    }
    if (data_ov008_021b2660.mode < 1) return;
    if (data_ov008_021b2660.mode > 5) return;
    if (func_ov008_021b1dbc() != 0) {
        func_ov008_021ab3a4(0xe3, 0, 0, 0, (data_ov008_021b2660.flags & 0x400) ? 0x18 : 0x17, 2, 0x400, 0);
    }
    data_ov008_021b2660.flags &= ~0x400;
}




