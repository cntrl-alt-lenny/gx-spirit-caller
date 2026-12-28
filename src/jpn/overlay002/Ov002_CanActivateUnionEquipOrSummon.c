#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_FindFreeSpellZone(int self);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateUnionEquipOrSummon(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_CanActivateOncePerTurn(effect, context) == 0) {
        return 0;
    }
    if (effect->slot <= LAST_MONSTER_SLOT) {
        return Ov002_FindFreeSpellZone(effect->player) >= 0;
    }
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) != 0) {
        return 2;
    }
    return 0;
}
