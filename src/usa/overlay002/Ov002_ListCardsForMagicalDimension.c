#include "../game/ov002_effect_steps.h"
#include "../game/card_text.h"
#include "../game/ov002_summon_rules.h"

extern u32 Card_GetType(int id);

/* Lists the hand card at handIndex if it is a monster of type 18 that can be Special Summoned. */
void Ov002_ListCardsForMagicalDimension(int player, int unusedEffectId, int handIndex) {
    int id = DUEL.players[player & 1].hand[handIndex].id;

    if (Card_IsMonster(id) == 0) {
        return;
    }
    if (Card_GetType(id) != 18) {
        return;
    }
    if (Ov002_CanSpecialSummonCard(player, id) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, handIndex);
}
