#include "../game/ov002_effect_steps.h"

extern int Card_IsThreePartMonsterGroup(int card);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);

/* Tests one hand card: another member of the group than the card that asks, which can be Special
 * Summoned. */
void Ov002_ListCardsForOtherHandGroupMember(int player, int effectId, int handIndex) {
    int id = DUEL.players[player & 1].hand[handIndex].id;

    if (Card_IsThreePartMonsterGroup(id) == 0 || id == effectId) {
        return;
    }
    if (Ov002_CanSpecialSummonCard(player, id) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, handIndex);
}
