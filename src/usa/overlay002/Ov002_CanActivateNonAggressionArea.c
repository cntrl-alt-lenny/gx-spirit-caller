#include "../game/ov002_duel.h"

struct Obj {
    u16 f0;
    u16 bit0 : 1;
};

struct Ov002Effect;
extern int Ov002_CanActivateWithDiscardCost(struct Obj *effect, struct Ov002Effect *q);

int Ov002_CanActivateNonAggressionArea(struct Obj *p, struct Ov002Effect *q) {
    if (gOv002_Duel.turnPlayer != p->bit0) {
        return 0;
    }
    if (gOv002_Duel.phase != 1) {
        return 0;
    }
    return Ov002_CanActivateWithDiscardCost(p, q);
}
