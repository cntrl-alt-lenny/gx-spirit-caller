#include "game/ov002_areas.h"
#include "ov002_core.h"

extern int Card_IsMonster(int id);
extern int Card_GetFrame(int id);
extern int data_ov002_022cf17c[];

void Ov002_ListCardsForDeckFrameTwoMonsters(int player, int unused1, int unused2) {
    int b0;
    unsigned int idx;
    unsigned int cnt;
    b0 = player & 1;
    idx = 0;
    cnt = *(unsigned int *)((char *)data_ov002_022cf17c + b0 * 0x868);
    if (cnt > idx) {
        struct Ov002Slot *row = (struct Ov002Slot *)((char *)data_ov002_022cf16c + b0 * 0x868 + 0x260);
        char *base = (char *)data_ov002_022cf16c + b0 * 0x868;
        do {
            int id = row->id;
            if (Card_IsMonster(id) != 0) {
                if (Card_GetFrame(id) == 2) {
                    Ov002_AddToCardList(player, DECK, idx);
                }
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x10));
    }
}
