#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern u32 Card_GetType(int id);
extern int Ov002_GetHandCardLevel(int side, int copy);     /* the Level of a copy in the hand */
extern int Ov002_CanSpecialSummonCard(int player, int cardId);     /* may the player Special Summon it? */

/* Lists the hand card at handIndex if it is a monster of type 7 and Level 2 or less that can be
 * summoned. */
void Ov002_ListCardsForMagnetCircleLV2(int player, int unusedEffectId, int handIndex) {
    int id = DUEL.players[player & 1].hand[handIndex].id;

    if (Card_IsMonster(id) == 0) {
        return;
    }
    if (Card_GetType(id) != 7) {
        return;
    }
    if (Ov002_GetHandCardLevel(player, COPY(DUEL.players[player & 1].hand[handIndex])) > 2) {
        return;
    }
    if (Ov002_CanSpecialSummonCard(player, id) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, handIndex);
}
