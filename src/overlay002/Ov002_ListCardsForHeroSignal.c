#include "game/ov002_areas.h"

extern char data_ov002_022cf16c[];
extern char data_ov002_022cf178[];
extern char data_ov002_022cf17c[];
extern int Card_IsElementalHero(int id);
extern unsigned int Card_GetLevel(int id);
extern int func_ov002_021c38c4(int side, int copy);
extern int func_ov002_021ca440(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
struct Entry {
    unsigned int id:13;
    unsigned int flag:1;
    unsigned int unused:8;
    unsigned int category:8;
    unsigned int rest:2;
};
void Ov002_ListCardsForHeroSignal(int player, int unused1, int unused2) {
    int offset = (player & 1) * 0x868;
    unsigned int i = 0;
    if (*(unsigned int *)(data_ov002_022cf178 + offset) > i) {
        int id;
        struct Entry *row;
        char *base = data_ov002_022cf16c + offset;
        row = (struct Entry *)(base + 0x120);
        do {
            id = row->id;
            if (Card_IsElementalHero(id) != 0 &&
                func_ov002_021c38c4(player, row->category * 2 + row->flag) <= 4 &&
                func_ov002_021ca440(player, id) != 0) {
                Ov002_AddToCardList(player, HAND, i);
            }
            i++;
            row++;
        } while (i < *(unsigned int *)(base + 0xc));
    }
    i = 0;
    if (*(unsigned int *)(data_ov002_022cf17c + offset) > i) {
        struct Entry *row;
        char *base = data_ov002_022cf16c + offset;
        int id;
        row = (struct Entry *)(base + 0x260);
        do {
            id = row->id;
            if (Card_IsElementalHero(id) != 0 &&
                (int)Card_GetLevel(id) <= 4 &&
                func_ov002_021ca440(player, id) != 0) {
                Ov002_AddToCardList(player, DECK, i);
            }
            i++;
            row++;
        } while (i < *(unsigned int *)(base + 0x10));
    }
}

