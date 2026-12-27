#include "game/ov002_areas.h"

/* Ov002_ListCardsForCallOfTheMummy: sibling of Ov002_ListCardsForDragonHandSummon for type 2. */
#include "ov002_core.h"
extern unsigned int Card_GetType(int id);
extern int func_ov002_021ca360(int player, int id);
void Ov002_ListCardsForCallOfTheMummy(int player, int arg1, int idx) {
    int id = ((struct Ov002Slot *)((char *)data_ov002_022cf08c + (player & 1) * 0x868 + idx * 4 + 288))->id;
    if (Card_GetType(id) != 2)
        return;
    if (func_ov002_021ca360(player, id) == 0)
        return;
    Ov002_AddToCardList(player, HAND, idx);
}
