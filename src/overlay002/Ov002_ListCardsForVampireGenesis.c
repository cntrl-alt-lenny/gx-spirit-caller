#include "game/ov002_areas.h"

struct Slot { unsigned id:13; unsigned flag:1; unsigned unused:8; unsigned category:8; unsigned rest:2; };
struct Context { char pad[0xc]; unsigned short value; };
struct State { char pad[0x48c]; struct Context *context; };
extern struct State data_ov002_022ce288;
extern char data_ov002_022cf16c[];
struct CountRow { unsigned int count; char pad[0x864]; };
extern struct CountRow data_ov002_022cf180[];
extern int Card_IsMonster(int id);
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_GoesToGrave(int arg0);
extern int func_ov002_021c33e4(int player, int gravePlayer, int graveIndex);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForVampireGenesis(int player, int unused, int idx) {
    int id;
    int value = data_ov002_022ce288.context->value;
    if (value == 0) {
        unsigned int offset = ((unsigned int)player & 1) * 0x868;
        unsigned int base = (unsigned int)data_ov002_022cf16c + offset;
        id = ((struct Slot *)(base + idx * 4 + 0x120))->id;
        unsigned int i;
        struct Slot *row;
        char *countbase;
        if (Card_IsMonster(id) == 0) return;
        if (Card_GetType(id) != 2) return;
        if ((int)Card_GetLevel(id) <= 1) return;
        countbase = data_ov002_022cf16c + offset;
        if (Ov002_GoesToGrave(((struct Slot *)(countbase + 0x120))[idx].category * 2 + ((struct Slot *)(countbase + 0x120))[idx].flag) == 0) return;
        id = Card_GetLevel(id);
        i = 0;
        if (*(unsigned int *)((char *)data_ov002_022cf180 + offset) > i) {
            row = (struct Slot *)(base + 0x418);
            do {
                int other = row->id;
                if (Card_GetType(other) == 2 && (int)Card_GetLevel(other) < id && func_ov002_021c33e4(player, player, i) != 0) {
                    Ov002_AddToCardList(player, HAND, idx);
                    return;
                }
                i++;
                row++;
            } while (i < *(unsigned int *)(countbase + 0x14));
        }
    } else {
        int side = player & 1;
        unsigned int i = 0;
        if (data_ov002_022cf180[side].count > i) {
            struct Slot *row;
            char *base = data_ov002_022cf16c + side * 0x868;
            row = (struct Slot *)(base + 0x418);
            do {
                int id = row->id;
                if (Card_IsMonster(id) != 0 && Card_GetType(id) == 2 && (int)Card_GetLevel(id) < value && func_ov002_021c33e4(player, player, i) != 0) {
                    Ov002_AddToCardList(player, GRAVE, i);
                }
                i++;
                row++;
            } while (i < *(unsigned int *)(base + 0x14));
        }
    }
}
