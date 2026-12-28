#include "../game/ov002_field.h"

extern int Card_IsVehicroid(int id);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern int Ov002_CanFuseFromHandOrField(int player, int fusionId);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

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
