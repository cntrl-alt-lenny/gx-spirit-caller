#include "game/ov002_areas.h"
#include <nitro/types.h>

extern char data_ov002_022cf08c[];

extern int Card_IsMonster(int id);
extern int Card_GetLevel(int id);
extern int Card_IsNormalMonster(int id);
extern int func_ov002_021ca360(int player, int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

#define LOW13(x) (((unsigned)((x) << 19)) >> 19)

void Ov002_ListCardsForNormalHandSummonLevelFiveUp(int player, int unused1, int idx) {
    char *row = data_ov002_022cf08c + (player & 1) * 0x868;
    int entry = *(int *)(row + idx * 4 + 0x120);
    int id = LOW13(entry);

    if (!Card_IsMonster(id)) {
        return;
    }
    if (Card_GetLevel(id) < 5) {
        return;
    }
    if (!Card_IsNormalMonster(id)) {
        return;
    }
    if (!func_ov002_021ca360(player, id)) {
        return;
    }
    Ov002_AddToCardList(player, HAND, idx);
}
