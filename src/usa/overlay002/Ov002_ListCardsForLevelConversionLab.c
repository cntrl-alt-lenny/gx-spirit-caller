#include "game/ov002_areas.h"

/* Ov002_ListCardsForLevelConversionLab: if the player's idx card maps (Card_IsMonster) to a
 * nonzero type, post a kind-11 entry to Ov002_AddToCardList. */
#include "ov002_core.h"
extern int Card_IsMonster(int id);
void Ov002_ListCardsForLevelConversionLab(int player, int arg1, int idx) {
    int id = ((struct Ov002Slot *)((char *)data_ov002_022cf08c + (player & 1) * 0x868 + idx * 4 + 288))->id;
    if (Card_IsMonster(id) == 0)
        return;
    Ov002_AddToCardList(player, HAND, idx);
}
