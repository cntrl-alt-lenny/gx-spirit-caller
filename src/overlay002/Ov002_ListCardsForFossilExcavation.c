#include "game/ov002_areas.h"
#include "ov002_core.h"

extern int data_ov002_022cf180[];
extern int Card_GetType(int id);
extern int func_ov002_021c33e4(int player, int gravePlayer, int graveIndex);

void Ov002_ListCardsForFossilExcavation(int player, int unused1, int unused2) {
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = *(unsigned int *)((char *)data_ov002_022cf180 + b0 * 0x868);
    if (cnt > idx) {
        struct Ov002Slot *row = (struct Ov002Slot *)((char *)data_ov002_022cf16c + b0 * 0x868 + 0x418);
        char *base = (char *)data_ov002_022cf16c + b0 * 0x868;
        do {
            if (Card_GetType(row->id) == 0x9 && func_ov002_021c33e4(player, player, idx) != 0) {
                Ov002_AddToCardList(player, GRAVE, idx);
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x14));
    }
}
