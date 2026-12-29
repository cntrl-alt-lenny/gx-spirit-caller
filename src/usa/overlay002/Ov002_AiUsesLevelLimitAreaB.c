#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_prediction.h"

int Ov002_AiUsesLevelLimitAreaB(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountActiveCardsOf(effect->player, GRAVITY_BIND, -1) != 0) {
        return 0;
    }
    if (Ov002_AiCompareBoards(effect->player) > 0) {
        return 0;
    }
    return Ov002_AiAcceptsFieldDuplicate(effect, previous);
}
