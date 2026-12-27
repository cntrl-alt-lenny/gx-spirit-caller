#include "game/ov002_areas.h"

/* Ov002_ListCardsForDestinyDraw: kind-11 post if the idx card maps nonzero and
 * Card_IsDestinyHero holds. */
#include "ov002_core.h"
extern int Card_IsMonster(int id);
extern int Card_IsDestinyHero(int id);
void Ov002_ListCardsForDestinyDraw(int player, int arg1, int idx) {
    int id = ((struct Ov002Slot *)((char *)data_ov002_022cf16c + (player & 1) * 0x868 + idx * 4 + 288))->id;
    if (Card_IsMonster(id) == 0)
        return;
    if (Card_IsDestinyHero(id) == 0)
        return;
    Ov002_AddToCardList(player, HAND, idx);
}
