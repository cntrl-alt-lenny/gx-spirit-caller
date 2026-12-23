#include "../game/ov002_duel.h"

typedef struct {
    u16 pad0;
    u16 side : 1;
    u16 f1 : 15;
    u16 p0 : 6;
    u16 id : 9;
    u16 p1 : 1;
} Obj;

extern int func_ov002_021b98d4(int, int);
extern void func_ov002_021d7c1c(Obj *, int, void *);

int func_ov002_0222d4e8(Obj *p)
{
    int idx = func_ov002_021b98d4(p->side, p->id);
    if (idx >= 0) {
        func_ov002_021d7c1c(p, p->side, &data_ov002_022cf08c.players[p->side & 1].grave[idx]);
    }
    return 0;
}
