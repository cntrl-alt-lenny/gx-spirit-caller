#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

extern int Ov002_CanActivateWithDiscardCost(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateNonAggressionArea(Ov002Effect *p, Ov002Effect *q) {
    if (gOv002_Duel.turnPlayer != p->player) {
        return 0;
    }
    if (gOv002_Duel.phase != 1) {
        return 0;
    }
    return Ov002_CanActivateWithDiscardCost(p, q);
}
