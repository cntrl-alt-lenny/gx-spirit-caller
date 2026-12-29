#include "../game/ov002_effect_choices.h"
#include "../game/ov002_field.h"
#include "../game/ov002_fusion_rules.h"
#include "../game/ov002_summon_rules.h"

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
