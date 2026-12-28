#include <nnsys/g2d.h>

typedef struct {
    char pad0[8];
    void *ptrs[24];
    char pad68[8];
    unsigned short h70[24];
    unsigned short ha0[24];
    unsigned int wd0;
} Q;

typedef struct {
    char pad0[0x79];
    unsigned char n;
    char pad7a[0x98 - 0x7a];
    Q q;
} Obj;

struct CellAnimation;
extern int CellAnimation_IsPlaying(struct CellAnimation *sprite);
struct CellAnimation;
extern void CellAnimation_SetFrame(struct CellAnimation *sprite, unsigned short frame);
struct CellAnimation;
extern void CellAnimation_SetActive(struct CellAnimation *sprite, int active);
struct CellAnimation;
extern unsigned short CellAnimation_GetFrameCount(struct CellAnimation *sprite);

int Script_TickCellAnimations(Obj *o) {
    void *v;

    Q *q;
    unsigned short b;
    unsigned short a;
    int i;

    q = &o->q;
    for (i = 0; i < 0x18; i++) {
        if (i >= o->n) {
            continue;
        }
        if (!(q->wd0 & (1 << i))) {
            continue;
        }
        v = q->ptrs[i];
        a = q->h70[i];
        b = q->ha0[i];
        if (v == 0) {
            continue;
        }
        if (a != 0) {
            continue;
        }
        NNS_G2dTickCellAnimation(v, 0x1000);
        if (CellAnimation_IsPlaying(v) != 0) {
            continue;
        }
        if (b & 1) {
            CellAnimation_SetFrame(v, 0);
            CellAnimation_SetActive(v, 1);
        } else {
            CellAnimation_SetFrame(v, (unsigned short)(CellAnimation_GetFrameCount(v) - 1));
        }
    }
    return 1;
}
