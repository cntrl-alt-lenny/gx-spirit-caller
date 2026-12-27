#include "game/ov002_areas.h"

/* Ov002_ListCardsForRitualForegone: kind-11 post if Card_IsRitualMonster of the idx card holds and
 * func_ov002_021ca310 holds. */
#include "ov002_core.h"
extern int Card_IsRitualMonster(int id);
extern int func_ov002_021ca310(int player, int id);
void Ov002_ListCardsForRitualForegone(int player, int arg1, int idx) {
    int id = ((struct Ov002Slot *)((char *)data_ov002_022cf08c + (player & 1) * 0x868 + idx * 4 + 288))->id;
    if (Card_IsRitualMonster(id) == 0)
        return;
    if (func_ov002_021ca310(player, id) == 0)
        return;
    Ov002_AddToCardList(player, HAND, idx);
}
