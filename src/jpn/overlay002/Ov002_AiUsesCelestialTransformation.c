#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CountInHand(int player, int cardId);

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
