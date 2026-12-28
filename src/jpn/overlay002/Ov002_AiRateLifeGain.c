#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountInHand(int player, int cardId);
extern int Ov002_CountInDeck(int player, int cardId);

int Ov002_AiRateLifeGain(int player) {
    if (Ov002_CountActiveCardsOf(1 - player, BAD_REACTION_TO_SIMOCHI, -1) != 0) {
        return 0;
    }
    if (Ov002_CountActiveCardsOf(player, FIRE_PRINCESS, -1) != 0) {
        return 2;
    }
    return (Ov002_CountInHand(player, FIRE_PRINCESS) + Ov002_CountInDeck(player,
            FIRE_PRINCESS)) <= 0;
}
