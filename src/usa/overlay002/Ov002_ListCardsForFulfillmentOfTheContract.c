#include "game/ov002_areas.h"
#include "ov002_core.h"

extern int Card_IsRitualMonster(int id);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern char data_ov002_022cf0a0[];

void Ov002_ListCardsForFulfillmentOfTheContract(int player, int unused1, int unused2) {
    int b0;
    unsigned int idx;
    unsigned int cnt;
    b0 = player & 1;
    idx = 0;
    cnt = *(unsigned int *)((char *)data_ov002_022cf0a0 + b0 * 0x868);
    if (cnt > idx) {
        struct Ov002Slot *row = (struct Ov002Slot *)((char *)data_ov002_022cf08c + b0 * 0x868 + 0x418);
        char *base = (char *)data_ov002_022cf08c + b0 * 0x868;
        do {
            int id = row->id;
            if (Card_IsRitualMonster(id) != 0) {
                if (func_ov002_021c3304(player, player, idx) != 0) {
                    Ov002_AddToCardList(player, GRAVE, idx);
                }
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x14));
    }
}
