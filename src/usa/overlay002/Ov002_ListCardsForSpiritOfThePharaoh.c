#include "game/ov002_areas.h"
#include "ov002_core.h"

extern int Card_IsMonster(int id);
extern int Card_GetFrame(int id);
extern int Card_GetType(int id);
extern unsigned int Card_GetLevel(int id);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern char data_ov002_022cf0a0[];

void Ov002_ListCardsForSpiritOfThePharaoh(int player, int arg1, int unused2) {
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = *(unsigned int *)((char *)data_ov002_022cf0a0 + b0 * 0x868);
    if (cnt > idx) {
        int id;
        char *base = (char *)data_ov002_022cf08c + b0 * 0x868;
        struct Ov002Slot *row = (struct Ov002Slot *)((char *)data_ov002_022cf08c + b0 * 0x868 + 0x418);
        do {
            id = row->id;
            if (Card_IsMonster(id) != 0) {
                if (Card_GetFrame(id) == 0) {
                    if (Card_GetType(id) == Card_GetType(arg1)) {
                        if ((int)Card_GetLevel(id) <= 2) {
                            if (func_ov002_021c3304(player, player, idx) != 0) {
                                Ov002_AddToCardList(player, GRAVE, idx);
                            }
                        }
                    }
                }
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x14));
    }
}
