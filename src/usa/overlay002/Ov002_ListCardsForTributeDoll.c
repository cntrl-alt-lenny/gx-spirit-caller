#include "game/ov002_areas.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_summon_rules.h"

/* Ov002_ListCardsForTributeDoll: adds this hand card to the card list if it has level 7 and can be
 * Special Summoned. */
#include "../game/ov002_duel.h"

void Ov002_ListCardsForTributeDoll(int player, int unused, int index) {
    Ov002CardWord *card = &gOv002_Duel.players[player & 1].hand[index];
    int id = card->id;

    if (Ov002_GetHandCardLevel(player, card->index * 2 + card->player) != 7) {
        return;
    }
    if (Ov002_CanSpecialSummonCard(player, id) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, index);
}
