#include "game/ov002_duel.h"

typedef struct {
    u16 pad0;
    u16 side : 1;
    u16 f1 : 15;
    u16 p0 : 6;
    u16 id : 9;
    u16 p1 : 1;
} Obj;

extern int func_ov002_021b99b4(int, int);
extern void func_ov002_021d7d0c(Obj *, int, void *);

int func_ov002_0222d5d8(Obj *p)
{
    int idx = func_ov002_021b99b4(p->side, p->id);
    if (idx >= 0) {
        func_ov002_021d7d0c(p, p->side, &data_ov002_022cf16c.players[p->side & 1].grave[idx]);
    }
    return 0;
}
