#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesInfernoFireBlast(Ov002Effect *effect) {
    if (DUEL.players[(1 - effect->player) & 1].lifePoints <= 0x960) {
        return 1;
    }
    if (Ov002_CountInHand(effect->player, RED_EYES_DARKNESS_DRAGON) != 0) {
        return 1;
    }
    return Ov002_CountSpellsAndTraps(1 - effect->player) > 0;
}
