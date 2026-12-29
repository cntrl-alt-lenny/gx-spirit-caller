#include "../game/ov002_field.h"
#include "../game/ov002_fusion_rules.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_summon_rules.h"

extern int Card_IsVehicroid(int id);

/* Lists the Vehicroid fusion monsters that could be fused now. */
void Ov002_ListCardsForVehicroidConnectionZone(int player, int unusedCard, int unusedFilter) {
    unsigned i;
    Ov002CardWord *card;

    i = 0;
    if (i < DUEL.players[player & 1].extraCount) {
        card = DUEL.players[player & 1].extra;
        do {
            int id = card->id;
            if (Card_IsVehicroid(id) != 0 &&
                    Ov002_IsSummonTypeAndAttributeAllowed(player, id) != 0 &&
                    Ov002_CanFuseFromHandOrField(player, id) != 0) {
                Ov002_AddToCardList(player, EXTRA_DECK, i);
            }
            i++;
            card++;
        } while (i < DUEL.players[player & 1].extraCount);
    }
}
