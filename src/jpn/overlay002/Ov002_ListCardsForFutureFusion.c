#include "../game/ov002_effect_choices.h"
#include "../game/ov002_field.h"

/* Whether the player's restrictions let the card's type and attribute be summoned. */
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern int Ov002_CanFuseFromDeck(int player, int fusionId);
extern int Ov002_GetDeckFusionMaterialAction(int player, int area, int index);

/* With no Fusion Monster chosen yet, lists those the deck can make. Otherwise lists the deck's
 * materials. */
void Ov002_ListCardsForFutureFusion(int player, int unusedCard, int fusionId) {
    u32 i;

    if (fusionId == 0) {
        for (i = 0; i < DUEL.players[player & 1].extraCount; i++) {
            int id = DUEL.players[player & 1].extra[i].id;

            if (Ov002_IsSummonTypeAndAttributeAllowed(player, id) != 0) {
                if (Ov002_CanFuseFromDeck(player, id) != 0) {
                    Ov002_AddToCardList(player, EXTRA_DECK, i);
                }
            }
        }
    } else {
        for (i = 0; i < DUEL.players[player & 1].deckCount; i++) {
            if (Ov002_GetDeckFusionMaterialAction(player, DECK, i) != 0) {
                Ov002_AddToCardList(player, DECK, i);
            }
        }
    }
}
