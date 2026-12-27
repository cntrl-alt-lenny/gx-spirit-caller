#include "game/ov002_areas.h"

/* Ov002_ListCardsForBurialFromADifferentDimension: for both players, post kind 15 for each entry of the
 * removed list whose id maps nonzero and func_ov002_021c97ac accepts. */
#include "../game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern int func_ov002_021c97ac(int player, int area, int index);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForBurialFromADifferentDimension(int player, int unused1, int unused2) {
    int p;
    unsigned int j;
    int i;

    for (i = 0; i < 2; i++) {
        p = player ^ i;
        for (j = 0; j < data_ov002_022cf08c.players[p & 1].removedCount; j++) {
            if (Card_IsMonster(data_ov002_022cf08c.players[p & 1].removed[j].id) != 0 &&
                func_ov002_021c97ac(p, REMOVED, j) != 0)
                Ov002_AddToCardList(p, REMOVED, j);
        }
    }
}
