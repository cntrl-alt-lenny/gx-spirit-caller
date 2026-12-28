#include "../game/ov002_field.h"

extern u32 Card_GetType(int id);
extern int Card_IsRoid(int id);
extern int Ov002_GetHandCardLevel(int side, int copy);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

/* Lists the hand card if it is a roid of type 7, of Level 4 or lower, that may be summoned. The
 * address of the player's part is worked out in steps: indexing DUEL.players does not match. */
void Ov002_ListCardsForWonderGarage(int player, int unusedCardId, int index) {
    Ov002CardWord *hand;
    int id;
    int base;
    int row = player & 1;

    row *= (int)sizeof(Ov002Player);
    base = (int)&DUEL;
    row += base;
    hand = ((Ov002Player *)row)->hand;
    id = hand[index].id;
    if (Card_IsRoid(id) != 0 && Card_GetType(id) == 7 &&
            Ov002_GetHandCardLevel(player, COPY(hand[index])) <= 4 &&
            Ov002_CanSpecialSummonCard(player, id) != 0) {
        Ov002_AddToCardList(player, HAND, index);
    }
}
