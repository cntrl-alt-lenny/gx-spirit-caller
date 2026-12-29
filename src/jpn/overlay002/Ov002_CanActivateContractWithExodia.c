#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_card_search.h"

/* Needs Exodia Necross in the hand. The five Exodia cards in the grave are not checked for event 35. */
int Ov002_CanActivateContractWithExodia(Ov002Effect *effect, Ov002Effect *unusedContext) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, unusedContext) == 0) {
        return 0;
    }
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_CountInGraveByExactId(effect->player, RIGHT_LEG_OF_THE_FORBIDDEN_ONE) == 0) {
            return 0;
        }
        if (Ov002_CountInGraveByExactId(effect->player, LEFT_LEG_OF_THE_FORBIDDEN_ONE) == 0) {
            return 0;
        }
        if (Ov002_CountInGraveByExactId(effect->player, RIGHT_ARM_OF_THE_FORBIDDEN_ONE) == 0) {
            return 0;
        }
        if (Ov002_CountInGraveByExactId(effect->player, LEFT_ARM_OF_THE_FORBIDDEN_ONE) == 0) {
            return 0;
        }
        if (Ov002_CountInGraveByExactId(effect->player, EXODIA_THE_FORBIDDEN_ONE) == 0) {
            return 0;
        }
    }
    if (Ov002_CountInHand(effect->player, EXODIA_NECROSS) == 0) {
        return 0;
    }
    return 1;
}
