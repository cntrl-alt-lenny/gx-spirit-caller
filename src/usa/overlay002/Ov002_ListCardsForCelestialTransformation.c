#include "game/ov002_areas.h"

/* Ov002_ListCardsForCelestialTransformation: kind-11 post if the idx card maps nonzero, is type 17,
 * and func_ov002_021ca360 holds. */
#include "ov002_core.h"
extern int Card_IsMonster(int id);
extern int Card_GetType(int id);
extern int func_ov002_021ca360(int player, int id);
void Ov002_ListCardsForCelestialTransformation(int player, int arg1, int idx) {
    int id = ((struct Ov002Slot *)((char *)data_ov002_022cf08c + (player & 1) * 0x868 + idx * 4 + 288))->id;
    if (Card_IsMonster(id) == 0)
        return;
    if (Card_GetType(id) != 17)
        return;
    if (func_ov002_021ca360(player, id) == 0)
        return;
    Ov002_AddToCardList(player, HAND, idx);
}
