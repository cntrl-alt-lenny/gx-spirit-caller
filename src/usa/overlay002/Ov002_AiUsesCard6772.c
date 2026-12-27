#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountSlotMatches(unsigned int self, unsigned int code);

int Ov002_AiUsesCard6772(Ov002Effect *effect) {
    return Ov002_CountSlotMatches(effect->player, ELEMENTAL_HERO_NEOS) == 0;
}
