#include "game/ov002_areas.h"

typedef unsigned int u32;
struct Slot { u32 id:13; u32 flag:1; u32 pad:8; u32 index:8; u32 rest:2; };
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf098[];
extern char data_ov002_022cf09c[];
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetLevel(int id);
extern unsigned int func_ov002_021c37e4(int side, int copy);
extern int func_ov002_021ca360(int arg0, int arg1);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForNinjitsuArtOfTransformation(int player, int unused, int limitArg) {
    unsigned int limit = limitArg;
    int offset = (player & 1) * 0x868;
    unsigned int i = 0;
    if (i < *(unsigned int *)(data_ov002_022cf098 + offset)) {
        int id;
        struct Slot *row;
        char *base = data_ov002_022cf08c + offset;
        row = (struct Slot *)(base + 0x120);
        do {
            id = row->id;
            unsigned int type = Card_GetType(id);
            if (type == 10 || type == 11 || type == 16) {
                if (func_ov002_021c37e4(player, row->index * 2 + row->flag) <= limit) {
                    if (func_ov002_021ca360(player, id) != 0) {
                        if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, 0x12a1, row->index *
                                2 + row->flag) == 0) {
                            Ov002_AddToCardList(player, HAND, i);
                        }
                    }
                }
            }
            i++;
            row++;
        } while (i < *(unsigned int *)(base + 0xc));
    }
    i = 0;
    if (i < *(unsigned int *)(data_ov002_022cf09c + offset)) {
        int id;
        struct Slot *row;
        char *base = data_ov002_022cf08c + offset;
        row = (struct Slot *)(base + 0x260);
        do {
            id = row->id;
            unsigned int type = Card_GetType(id);
            if (type == 10 || type == 11 || type == 16) {
                if (Card_GetLevel(id) <= limit) {
                    if (func_ov002_021ca360(player, id) != 0) {
                        if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, 0x12a1, row->index *
                                2 + row->flag) == 0) {
                            Ov002_AddToCardList(player, DECK, i);
                        }
                    }
                }
            }
            i++;
            row++;
        } while (i < *(unsigned int *)(base + 0x10));
    }
}
