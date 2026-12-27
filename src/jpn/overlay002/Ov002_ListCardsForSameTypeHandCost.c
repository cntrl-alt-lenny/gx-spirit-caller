#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern int Card_IsMonster(int id);
extern int Ov002_GoesToGrave(int arg0);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);




void Ov002_ListCardsForSameTypeHandCost(int player, int id, int index) {
    int old = data_ov002_022cf08c.players[player & 1].hand[index].id;
    unsigned int attr;
    if (!Card_IsMonster(old)) return;
    attr = Card_GetType(old);
    if (attr != Card_GetType(id)) return;
    if (!Ov002_GoesToGrave(data_ov002_022cf08c.players[player & 1].hand[index].index * 2 + data_ov002_022cf08c.players[player & 1].hand[index].player)) return;
    Ov002_AddToCardList(player, HAND, index);
}
