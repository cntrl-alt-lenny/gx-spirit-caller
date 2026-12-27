#include "game/ov002_areas.h"
#include "ov002_core.h"

extern int Card_IsMonster(int id);
extern int func_020317c0(int id);
extern int Ov002_IsSpellTrapSetBlocked(int id);
extern int Ov002_FindFreeSpellZone(int self);
extern int Card_GetIcon(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForDustTornado(int player, int unused1, int idx) {
    char *rowptr = data_ov002_022cf16c + (player & 1) * 0x868;
    int id = (unsigned)(*(int *)(rowptr + idx * 4 + 0x120) << 19) >> 19;
    if (Card_IsMonster(id) != 0) {
        int r = func_020317c0(id);
        if (r == 0) {
            return;
        }
    }
    int r2 = Ov002_IsSpellTrapSetBlocked(id);
    if (r2 != 0) {
        return;
    }
    if (Ov002_FindFreeSpellZone(player) < 0) {
        int r3 = Card_GetIcon(id);
        if (r3 != 2) {
            return;
        }
    }
    Ov002_AddToCardList(player, HAND, idx);
}
