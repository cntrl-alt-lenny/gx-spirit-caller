#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountActiveCardsOf(unsigned int player, unsigned int id, int except);

int Ov002_AiUsesMetalmorph(Ov002Effect *effect) {
    return Ov002_CountActiveCardsOf(effect->player, RED_EYES_B_DRAGON, ~0) > 0;
}
