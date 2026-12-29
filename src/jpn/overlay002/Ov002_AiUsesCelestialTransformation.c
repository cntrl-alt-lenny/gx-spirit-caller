#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesCelestialTransformation(Ov002Effect *effect) {
    if (Ov002_CountFaceUpCardsOf(effect->player, AITSU) != 0) {
        if (Ov002_CountInHand(effect->player, KOITSU) != 0) {
            return 1;
        }
    }
    if (Ov002_CountFaceUpCardsOf(effect->player, SOITSU) != 0) {
        if (Ov002_CountInHand(effect->player, DOITSU) != 0) {
            return 1;
        }
    }
    return 0;
}
