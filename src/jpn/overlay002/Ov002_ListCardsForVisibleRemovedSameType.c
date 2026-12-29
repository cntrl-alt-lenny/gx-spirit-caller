#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/card_text.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_slot_stats.h"

extern unsigned int Card_GetType(int id);
void Ov002_ListCardsForVisibleRemovedSameType(int player, int card, int unused2) {
    unsigned i = 0;
    if (i < gOv002_Duel.players[player & 1].removedCount) {
        do {
            int id = gOv002_Duel.players[player & 1].removed[i].id;
            if (Card_IsMonster(id) != 0 &&
                Card_GetType(id) == Card_GetType(card) &&
                Ov002_IsCardVisible(player, REMOVED, i) != 0)
                Ov002_AddToCardList(player, REMOVED, i);
            i++;
        } while (i < gOv002_Duel.players[player & 1].removedCount);
    }
}
