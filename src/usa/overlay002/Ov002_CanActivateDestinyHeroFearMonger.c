#include "../game/ov002_chain.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_CanActivateSpecialSummonFromList(Ov002Effect *effect, Ov002Effect *unusedContext);

/* This copy must be in the grave, and its list must hold a monster to summon. */
int Ov002_CanActivateDestinyHeroFearMonger(Ov002Effect *effect, Ov002Effect *unusedContext) {
    if (Ov002_FindInGrave(effect->player, effect->copy) < 0) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonFromList(effect, unusedContext);
}
