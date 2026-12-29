#include "../game/ov002_effect_steps.h"
#include "../game/card_text.h"
#include "../game/ov002_summon_rules.h"

extern unsigned int Card_GetLevel(int id);
extern int Card_IsNormalMonster(int id);

/* The hand card at index filter, if it is a Normal Monster of level 5 or more that can be Special
 * Summoned. */
void Ov002_ListCardsForNormalHandSummonLevelFiveUp(int player, int unusedCard, int filter) {
    int id = DUEL.players[player & 1].hand[filter].id;

    if (!Card_IsMonster(id)) {
        return;
    }
    if ((int)Card_GetLevel(id) < 5) {
        return;
    }
    if (!Card_IsNormalMonster(id)) {
        return;
    }
    if (!Ov002_CanSpecialSummonCard(player, id)) {
        return;
    }
    Ov002_AddToCardList(player, HAND, filter);
}
