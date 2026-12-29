#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_summon_rules.h"

/*
 * Ov002_GetHandCardLevel  the copy's level, with modifiers
 * Ov002_CanSpecialSummonCard  may this card be Special Summoned?
 */

extern int Card_IsDestinyHero(int id);

/* Lists the hand card if it is a Destiny Hero of level 4 or lower that may be summoned. */
void Ov002_ListCardsForDSpirit(int player, int unusedEffectId, int handIndex) {
    int id = DUEL.players[player & 1].hand[handIndex].id;

    if (Card_IsDestinyHero(id) == 0) {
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
