#include "game/ov002_areas.h"

/* Ov002_ListCardsForNormalHandMonsters: kind-11 post gated by Card_IsNormalMonster of the idx card. */
#include "ov002_core.h"
extern int Card_IsNormalMonster(int id);
void Ov002_ListCardsForNormalHandMonsters(int player, int arg1, int idx) {
    int id = ((struct Ov002Slot *)((char *)data_ov002_022cf08c + (player & 1) * 0x868 + idx * 4 + 288))->id;
    if (Card_IsNormalMonster(id) == 0)
        return;
    Ov002_AddToCardList(player, HAND, idx);
}
