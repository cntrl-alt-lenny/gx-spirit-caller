#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_card_search.h"

int Ov002_CanActivateHEROFlash(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_CanRemoveFromGrave(effect->player, effect->player) == 0) {
            return 0;
        }
        if (Ov002_CountInGraveByExactId(effect->player, H_HEATED_HEART) == 0) {
            return 0;
        }
        if (Ov002_CountInGraveByExactId(effect->player, E_EMERGENCY_CALL) == 0) {
            return 0;
        }
        if (Ov002_CountInGraveByExactId(effect->player, R_RIGHTEOUS_JUSTICE) == 0) {
            return 0;
        }
        if (Ov002_CountInGraveByExactId(effect->player, O_OVERSOUL) == 0) {
            return 0;
        }
    }
    if (DUEL.players[effect->player & 1].deckCount == 0) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous);
}
