#include "../game/ov002_effect.h"

extern int Ov002_CountSpellsAndTraps(int a);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);

int Ov002_CanActivateTreebornFrog(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountSpellsAndTraps(effect->player) != 0) {
        return 0;
    }
    if (Ov002_CountFaceUpCardsOf(effect->player, effect->id) != 0) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous);
}
