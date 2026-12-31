#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/card_data.h"
#include "../game/card_text.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_summon_rules.h"

/* Lists the hand card if it is a level 4 monster with frame 0 that can be Special Summoned. */
void Ov002_ListCardsForTwoManCellBattle(int player, int unusedEffectId, int handIndex) {
    int id = gOv002_Duel.players[player & 1].hand[handIndex].id;
    if (Card_IsMonster(id) == 0) {
        return;
    }
    if (Card_GetFrame(id) != 0) {
        return;
    }
    if (Ov002_GetHandCardLevel(
                player, gOv002_Duel.players[player & 1].hand[handIndex].index * 2 +
                                gOv002_Duel.players[player & 1].hand[handIndex].player) != 4) {
        return;
    }
    if (Ov002_CanSpecialSummonCard(player, id) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, handIndex);
}
