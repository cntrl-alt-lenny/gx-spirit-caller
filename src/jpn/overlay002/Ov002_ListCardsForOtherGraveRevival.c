#include "game/ov002_areas.h"
#include "ov002_core.h"

extern int Card_IsMonster(int id);
extern char data_ov002_022cf0a0[];

struct Ov002Slot418 {
    unsigned id : 13;
    unsigned lo : 1;
    unsigned _pad1 : 8;
    unsigned hi : 8;
    unsigned _pad2 : 2;
};

void Ov002_ListCardsForOtherGraveRevival(int player, int unused, int val) {
    int b0;
    unsigned int idx;
    unsigned int cnt;
    unsigned int x;
    b0 = player & 1;
    idx = 0;
    cnt = *(unsigned int *)((char *)data_ov002_022cf0a0 + b0 * 0x868);
    if (cnt > idx) {
        struct Ov002Slot418 *row = (struct Ov002Slot418 *)((char *)data_ov002_022cf08c + b0 * 0x868 + 0x418);
        char *base = (char *)data_ov002_022cf08c + b0 * 0x868;
        do {
            if (Card_IsMonster(row->id) != 0 && func_ov002_021c3304(player, player, idx) != 0) {
                x = row->hi * 2 + row->lo;
                if (val != x) {
                    Ov002_AddToCardList(player, GRAVE, idx);
                }
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x14));
    }
}
