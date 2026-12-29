#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesXYZDragonCannon(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountActiveCardsOf(1 - effect->player, 0x1614, -1) != 0) {
        return 0;
    }
    if (Ov002_CountActiveCardsOf(1 - effect->player, BLUE_EYES_SHINING_DRAGON, -1) != 0) {
        return 0;
    }
    return Ov002_AiCanPayDiscard(effect, previous);
}
