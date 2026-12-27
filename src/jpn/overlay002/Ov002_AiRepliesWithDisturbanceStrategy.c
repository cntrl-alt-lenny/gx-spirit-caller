#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountActiveCardsOf(unsigned int player, unsigned int id, int except);

int Ov002_AiRepliesWithDisturbanceStrategy(Ov002Effect *effect) {
    return Ov002_CountActiveCardsOf(effect->player, SILENT_MAGICIAN_LV4, ~0) > 0;
}
