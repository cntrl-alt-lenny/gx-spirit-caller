#include "game/ov002_areas.h"

extern char data_ov002_022cf16c[];
struct Count { unsigned int count; char pad[0x864]; };
extern struct Count data_ov002_022cf17c[];
extern struct Count data_ov002_022cf180[];
extern int Card_IsMonster(int id);
extern int Card_IsDestinyHero(int id);
extern unsigned int Card_GetLevel(int id);
extern int func_ov002_021ca440(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
struct Slot { unsigned int id : 13; unsigned int rest : 19; };
struct Row { char pad[0x10]; unsigned int count13; unsigned int count14; struct Slot slots[1]; };
void Ov002_ListCardsForOverDestiny(int player, int unused, int limitArg) {
    unsigned int limit = limitArg;

    if (limit == 0) {
        int offset;
        int p = player & 1;
        unsigned int i = 0;
        struct Slot *slot;
        struct Row *row;
        int id;

        offset = p * 0x868;
        if (i < data_ov002_022cf180[p].count) {
            row = (struct Row *)(data_ov002_022cf16c + offset);
            slot = &row->slots[256];
            do {
                id = slot->id;
                if (Card_IsMonster(id) != 0 && Card_IsDestinyHero(id) != 0)
                    Ov002_AddToCardList(player, GRAVE, i);
                i++;
                slot++;
            } while (i < row->count14);
        }
    } else {
        int offset2;
        int p2 = player & 1;
        struct Slot *slot2;
        struct Row *row2;
        unsigned int j = 0;
        int id2;

        offset2 = p2 * 0x868;
        if (j < data_ov002_022cf17c[p2].count) {
            row2 = (struct Row *)(data_ov002_022cf16c + offset2);
            slot2 = (struct Slot *)((char *)row2 + 0x260);
            do {
                id2 = slot2->id;
                if (Card_IsMonster(id2) != 0 && Card_GetLevel(id2) <= (limit >> 1) && Card_IsDestinyHero(id2) != 0 && func_ov002_021ca440(player, id2) != 0)
                    Ov002_AddToCardList(player, DECK, j);
                j++;
                slot2++;
            } while (j < row2->count13);
        }
    }
}





