#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountSlotMatches(int player, int cardId);

int Ov002_AiUsesCard6772(Ov002Effect *effect) {
    return Ov002_CountSlotMatches(effect->player, ELEMENTAL_HERO_NEOS) == 0;
}
