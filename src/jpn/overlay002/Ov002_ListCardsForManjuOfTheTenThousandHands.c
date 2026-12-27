#include "game/ov002_areas.h"
#include "ov002_core.h"

extern int Card_GetFrame(int id);
extern int Card_GetIcon(int id);

void Ov002_ListCardsForManjuOfTheTenThousandHands(int player, int unused1, int unused2) {
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = *(unsigned int *)((char *)data_ov002_022cf09c + b0 * 0x868);
    if (cnt > idx) {
        struct Ov002Slot *row = (struct Ov002Slot *)((char *)data_ov002_022cf08c + b0 * 0x868 + 0x260);
        char *base = (char *)data_ov002_022cf08c + b0 * 0x868;
        do {
            int id = row->id;
            if (((int (*)(int))Card_GetFrame)(id) == 2 || Card_GetIcon(id) == 6) {
                Ov002_AddToCardList(player, DECK, idx);
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x10));
    }
}
