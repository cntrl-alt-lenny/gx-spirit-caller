#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern int Card_GetFrame(int id);
extern int Ov002_GetHandCardLevel(int side, int copy);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

/* Lists the hand card if it is a level 4 monster with frame 0 that can be Special Summoned. */
void Ov002_ListCardsForTwoManCellBattle(int player, int unusedEffectId, int handIndex) {
    int id = gOv002_Duel.players[player & 1].hand[handIndex].id;
    if (Card_IsMonster(id) == 0) return;
    if (Card_GetFrame(id) != 0) return;
    if (Ov002_GetHandCardLevel(player,
            gOv002_Duel.players[player & 1].hand[handIndex].index * 2 +
            gOv002_Duel.players[player & 1].hand[handIndex].player) != 4) return;
    if (Ov002_CanSpecialSummonCard(player, id) == 0) return;
    Ov002_AddToCardList(player, HAND, handIndex);
}
