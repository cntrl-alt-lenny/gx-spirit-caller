#include "../game/ov002_effect.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanActivateTreebornFrog(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountSpellsAndTraps(effect->player) != 0) {
        return 0;
    }
    if (Ov002_CountFaceUpCardsOf(effect->player, effect->id) != 0) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous);
}
