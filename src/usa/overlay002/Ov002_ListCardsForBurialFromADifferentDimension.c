#include "game/ov002_areas.h"
#include "../game/card_text.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_slot_stats.h"

/* Ov002_ListCardsForBurialFromADifferentDimension: for both players, post kind 15 for each
 * entry of the removed list whose id maps nonzero and Ov002_IsCardVisible accepts. */
#include "../game/ov002_duel.h"

void Ov002_ListCardsForBurialFromADifferentDimension(int player, int unused1, int unused2) {
    int p;
    unsigned int j;
    int i;

    for (i = 0; i < 2; i++) {
        p = player ^ i;
        for (j = 0; j < gOv002_Duel.players[p & 1].removedCount; j++) {
            if (Card_IsMonster(gOv002_Duel.players[p & 1].removed[j].id) != 0 &&
                Ov002_IsCardVisible(p, REMOVED, j) != 0) {
                Ov002_AddToCardList(p, REMOVED, j);
            }
        }
    }
}
