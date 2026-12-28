#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountInHand(int player, int cardId);

int Ov002_AiUsesExcavationOfMageStones(Ov002Effect *effect) {
    return Ov002_CountInHand(effect->player, SINISTER_SERPENT) || Ov002_CountInHand(effect->player,
            NIGHT_ASSAILANT);
}
