#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiRepliesWithDisturbanceStrategy(Ov002Effect *effect) {
    return Ov002_CountActiveCardsOf(effect->player, SILENT_MAGICIAN_LV4, ~0) > 0;
}
