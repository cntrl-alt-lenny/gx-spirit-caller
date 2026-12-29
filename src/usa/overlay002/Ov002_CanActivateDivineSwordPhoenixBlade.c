#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"

int Ov002_CanActivateDivineSwordPhoenixBlade(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous != 0) {
        return 0;
    }
    if (DUEL.turnPlayer != effect->player) {
        return 0;
    }
    if (DUEL.phase != MAIN_PHASE_1 && DUEL.phase != MAIN_PHASE_2) {
        return 0;
    }
    if (Ov002_FindLastInGraveByName(effect->player, effect->id) < 0) {
        return 0;
    }
    if (Ov002_CanRemoveFromGrave(effect->player, effect->player) == 0) {
        return 0;
    }
    return Ov002_CountListableCards(effect->player, effect->id, 0) >= 2;
}
