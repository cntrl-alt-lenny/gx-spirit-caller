#include "game/ov002_areas.h"
#include "game/card_text.h"
#include "game/ov002_list_actions.h"
#include "game/ov002_slot_stats.h"
#include "game/ov002_duel.h"

/* The visible monsters among the removed cards of both players, the given player first. */
void Ov002_ListCardsForBurialFromADifferentDimension(int player, int unused1, int unused2) {
    int side;
    unsigned int j;
    int i;

    for (i = 0; i < 2; i++) {
        side = player ^ i;
        for (j = 0; j < gOv002_Duel.players[side & 1].removedCount; j++) {
            if (Card_IsMonster(gOv002_Duel.players[side & 1].removed[j].id) != 0 &&
                Ov002_IsCardVisible(side, REMOVED, j) != 0) {
                Ov002_AddToCardList(side, REMOVED, j);
            }
        }
    }
}
