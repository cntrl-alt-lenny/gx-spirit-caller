#include "game/card_ids.h"
#include "../game/ov002_field.h"

extern int Ov002_IsCardProhibited(int cardId, int copy);
extern int Ov002_CountActiveCards(int id);

/* The card is not prohibited, and the player can pay 500 Life Points for each Chain Energy with
 * some left. */
int Ov002_PassesCardBanAndLifePointChecks(int player, int cardId) {
    if (Ov002_IsCardProhibited(cardId, -1) != 0) {
        return 0;
    }
    return DUEL.players[player & 1].lifePoints > Ov002_CountActiveCards(CHAIN_ENERGY) * 500;
}
