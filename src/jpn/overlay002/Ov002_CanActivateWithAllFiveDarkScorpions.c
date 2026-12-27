#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFaceUpCardsOf(int player, int id);

int Ov002_CanActivateWithAllFiveDarkScorpions(Ov002Effect *effect) {
    if (effect->id == DARK_SCORPION_COMBINATION) {
        if (TURN.turnPlayer != effect->player) {
            return 0;
        }
        if ((unsigned int)TURN.phase > 3U) {
            return 0;
        }
    }
    if (Ov002_CountFaceUpCardsOf(effect->player, DON_ZALOOG) == 0) {
        return 0;
    }
    if (Ov002_CountFaceUpCardsOf(effect->player, CLIFF_THE_TRAP_REMOVER) == 0) {
        return 0;
    }
    if (Ov002_CountFaceUpCardsOf(effect->player, DARK_SCORPION_CHICK_THE_YELLOW) == 0) {
        return 0;
    }
    if (Ov002_CountFaceUpCardsOf(effect->player, DARK_SCORPION_GORG_THE_STRONG) == 0) {
        return 0;
    }
    if (Ov002_CountFaceUpCardsOf(effect->player, DARK_SCORPION_MEANAE_THE_THORN) != 0) {
        return 2;
    }
    return 0;
}
