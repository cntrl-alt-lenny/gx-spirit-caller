#include "game/ov002_areas.h"

extern int Card_IsDestinyHero(int id);
extern int func_ov002_021c38c4(int side, int copy);
extern int func_ov002_021ca440(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
extern char data_ov002_022cf16c[];
struct Slot {
    unsigned int id:13;
    unsigned int flag:1;
    unsigned int pad:8;
    unsigned int index:8;
    unsigned int tail:2;
};
void Ov002_ListCardsForDSpirit(int player, int unused, int idx)
{
    int offset = (player & 1) * 0x868;
    struct Slot *row = (struct Slot *)(offset + (unsigned int)data_ov002_022cf16c + 0x120);
    int id = row[idx].id;
    if (Card_IsDestinyHero(id) == 0) return;
    if (func_ov002_021c38c4(player, row[idx].index * 2 + row[idx].flag) > 4) return;
    if (func_ov002_021ca440(player, id) == 0) return;
    Ov002_AddToCardList(player, HAND, idx);
}
