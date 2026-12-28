#include "../game/ov002_ai.h"
#include "../game/ov002_field.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountSlotMatches(int self, int arg2);
extern int Ov002_CountInHand(int player, int cardId);

/* Use it when the opponent's Grave holds five or more cards. With Exchange of the Spirit in hand or on
 * the field, over 1000 LP and 15 cards in the own Grave are reason enough too. */
int Ov002_AiUsesSoulRelease(Ov002Effect *effect) {
    int player = effect->player;

    if (DUEL.players[(1 - player) & 1].graveCount >= 5) {
        return 1;
    }
    if (Ov002_CountInHand(player, EXCHANGE_OF_THE_SPIRIT) != 0 ||
            Ov002_CountSlotMatches(effect->player, EXCHANGE_OF_THE_SPIRIT) != 0) {
        if (DUEL.players[effect->player & 1].lifePoints > 1000) {
            if (DUEL.players[effect->player & 1].graveCount >= 15) {
                return 1;
            }
        }
    }
    return 0;
}
