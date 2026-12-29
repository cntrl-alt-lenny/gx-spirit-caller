#include "../game/ov002_effect_steps.h"
#include "../game/ov002_summon_rules.h"

extern int Card_IsNeoSpacian(int card);

/* Tests one hand card: a Neo-Spacian that can be Special Summoned. */
void Ov002_ListCardsForCommonSoul(int player, int unusedEffectId, int handIndex) {
    int id = DUEL.players[player & 1].hand[handIndex].id;

    if (Card_IsNeoSpacian(id) == 0) {
        return;
    }
    if (Ov002_CanSpecialSummonCard(player, id) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, handIndex);
}
