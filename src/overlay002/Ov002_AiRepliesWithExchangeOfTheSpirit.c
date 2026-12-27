#include "game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern char data_ov002_022cf17c[];
extern char data_ov002_022cf180[];
extern int Ov002_CountInHand(int, int);
extern int Ov002_CountSlotMatches(int self, int);

int Ov002_AiRepliesWithExchangeOfTheSpirit(Ov002Effect *effect) {
    int player = effect->player;
    int opponentOffset = 1 - player;
    int ownOffset = player & 1;

    ownOffset *= (int)sizeof(Ov002Player);
    opponentOffset = (opponentOffset & 1) * (int)sizeof(Ov002Player);
    unsigned int deckCount = *(unsigned int *)(data_ov002_022cf17c + ownOffset);
    unsigned int opponentGraveCount = *(unsigned int *)(data_ov002_022cf180 + opponentOffset);
    if (deckCount < 5) {
        if (*(unsigned int *)(data_ov002_022cf17c + opponentOffset) > deckCount) {
            return 1;
        }
    }
    if (opponentGraveCount >= *(unsigned int *)(data_ov002_022cf17c + opponentOffset)) {
        return 0;
    }
    if (opponentGraveCount >= *(unsigned int *)(data_ov002_022cf180 + ownOffset)) {
        return 0;
    }
    if (opponentGraveCount != 0) {
        if (Ov002_CountInHand(player, SOUL_RELEASE) != 0 || Ov002_CountSlotMatches(effect->player,
                SOUL_RELEASE) != 0) {
            return 0;
        }
    }
    return 1;
}
