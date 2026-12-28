#include "../game/ov002_battle.h"

extern int Ov002_CardHasAttribute(int id, int attribute);
extern int Ov002_GetHandCardLevel(int side, int copy);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

/* Lists the hand card at `handIndex` if it is a DARK monster of Level 4 or less that may
 * be Special Summoned. */
void Ov002_ListCardsForHiddenSoldiers(int player, int unusedCard, int handIndex) {
    int id = DUEL.players[player & 1].hand[handIndex].id;

    if (Ov002_CardHasAttribute(id, ATTR_DARK) == 0) {
        return;
    }
    if (Ov002_GetHandCardLevel(player, COPY(DUEL.players[player & 1].hand[handIndex])) > 4) {
        return;
    }
    if (Ov002_CanSpecialSummonCard(player, id) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, handIndex);
}
