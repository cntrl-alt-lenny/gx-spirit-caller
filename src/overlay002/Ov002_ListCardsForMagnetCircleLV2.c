#include "game/ov002_areas.h"

extern char data_ov002_022cf16c[];
extern int Card_IsMonster(int id);
extern unsigned int Card_GetType(int id);
extern int func_ov002_021c38c4(int side, int copy);
extern int func_ov002_021ca440(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
struct Entry {
    unsigned int id:13;
    unsigned int flag:1;
    unsigned int pad:8;
    unsigned int index:8;
    unsigned int tail:2;
};
void Ov002_ListCardsForMagnetCircleLV2(int player, int unused, int idx) {
    int off = (player & 1) * 0x868;
    struct Entry *entries = (struct Entry *)(off + (unsigned int)data_ov002_022cf16c + 0x120);
    int id = entries[idx].id;
    if (Card_IsMonster(id) == 0) return;
    if (Card_GetType(id) != 7) return;
    if (func_ov002_021c38c4(player, entries[idx].index * 2 + entries[idx].flag) > 2) return;
    if (func_ov002_021ca440(player, id) == 0) return;
    Ov002_AddToCardList(player, HAND, idx);
}


