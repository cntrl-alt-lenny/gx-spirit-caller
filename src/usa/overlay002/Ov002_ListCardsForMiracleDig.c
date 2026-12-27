#include "game/ov002_areas.h"
#include "ov002_core.h"

extern int data_ov002_022cf0a8[];
extern int Card_IsMonster(int id);
extern int func_ov002_021c97ac(int player, int area, int index);

void Ov002_ListCardsForMiracleDig(int player, int unused1, int unused2) {
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = *(unsigned int *)((char *)data_ov002_022cf0a8 + b0 * 0x868);
    if (cnt > idx) {
        struct Ov002Slot *row = (struct Ov002Slot *)((char *)data_ov002_022cf08c + b0 * 0x868 + 0x5d0);
        char *base = (char *)data_ov002_022cf08c + b0 * 0x868;
        do {
            int id = row->id;
            if (Card_IsMonster(id) != 0 && func_ov002_021c97ac(player, REMOVED, idx) != 0) {
                Ov002_AddToCardList(player, REMOVED, idx);
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x1c));
    }
}
