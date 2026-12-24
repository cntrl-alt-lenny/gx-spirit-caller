#include "../game/ov002_duel.h"

struct Obj {
    u16 f0;
    u16 bit0 : 1;
};

extern int func_ov002_021ff264(struct Obj *p, int q);

int Ov002_CanActivateNonAggressionArea(struct Obj *p, int q) {
    if (data_ov002_022cf08c.turnPlayer != p->bit0) {
        return 0;
    }
    if (data_ov002_022cf08c.phase != 1) {
        return 0;
    }
    return func_ov002_021ff264(p, q);
}
