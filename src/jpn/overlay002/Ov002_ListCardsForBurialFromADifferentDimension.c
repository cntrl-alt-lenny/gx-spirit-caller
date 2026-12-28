#include "game/ov002_areas.h"

/* Ov002_ListCardsForBurialFromADifferentDimension: for both players, post kind 15 for each entry of the
 * removed list whose id maps nonzero and Ov002_IsCardVisible accepts. */
#include "../game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern int Ov002_IsCardVisible(int player, int area, int index);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForBurialFromADifferentDimension(int player, int unused1, int unused2) {
    int p;
    unsigned int j;
    int i;

    for (i = 0; i < 2; i++) {
        p = player ^ i;
        for (j = 0; j < gOv002_Duel.players[p & 1].removedCount; j++) {
            if (Card_IsMonster(gOv002_Duel.players[p & 1].removed[j].id) != 0 &&
                Ov002_IsCardVisible(p, REMOVED, j) != 0)
                Ov002_AddToCardList(p, REMOVED, j);
        }
    }
}
