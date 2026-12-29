#include "../game/ov002_battle.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_rules.h"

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
