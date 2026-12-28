#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountInHand(int player, int cardId);
extern int Ov002_CountSlotMatches(int player, int cardId);

/* With fewer than five cards left, skip the other checks if the opposing Deck is larger. */
int Ov002_AiRepliesWithExchangeOfTheSpirit(Ov002Effect *effect) {
    int player = effect->player;
    int opponent = 1 - player;
    u32 opponentGraveCount = DUEL.players[opponent & 1].graveCount;
    u32 deckCount = DUEL.players[player & 1].deckCount;

    if (deckCount < 5) {
        if (DUEL.players[opponent & 1].deckCount > deckCount) {
            return 1;
        }
    }
    if (opponentGraveCount >= DUEL.players[opponent & 1].deckCount) {
        return 0;
    }
    if (opponentGraveCount >= DUEL.players[player & 1].graveCount) {
        return 0;
    }
    if (opponentGraveCount != 0) {
        if (Ov002_CountInHand(player, SOUL_RELEASE) != 0 ||
                Ov002_CountSlotMatches(effect->player, SOUL_RELEASE) != 0) {
            return 0;
        }
    }
    return 1;
}
