#include "game/ov002_areas.h"
#include "ov002_core.h"

extern int Card_IsMonster(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern char data_ov002_022cf0a0[];

struct Ov002Slot418 {
    unsigned id : 13;
    unsigned _p0 : 1;
    unsigned lo : 1;
    unsigned _pad : 17;
};

void Ov002_ListCardsForOpponentGraveByAttribute(int player, int unused1, int unused2) {
    unsigned int idx = 0;
    struct Ov002Slot418 *row;
    char *base;
    int opp = 1 - player;
    int b0 = opp & 1;
    if (*(unsigned int *)((char *)data_ov002_022cf0a0 + b0 * 0x868) > idx) {
        base = (char *)data_ov002_022cf08c + b0 * 0x868;
        row = (struct Ov002Slot418 *)(base + 0x418);
        do {
            int id = row->id;
            if (Card_IsMonster(id) != 0 && func_ov002_021ca310(player, id) != 0) {
                if (Card_IsSpecialSummonOnly(id) == 0 || row->lo != 0) {
                    Ov002_AddToCardList(opp, GRAVE, idx);
                }
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x14));
    }
}
