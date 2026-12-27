#include "../game/ov002_effect_steps.h"

extern int data_ov002_022cf0a8[];
extern int Card_IsMonster(int id);
extern int func_ov002_021c3528(int, int, int);
extern int func_ov002_021c97ac(int player, int area, int index);

void Ov002_ListCardsForVisibleRemovedSummons(int player, int unusedEffectId, int unusedFilter) {
    unsigned int count = *(unsigned int *)((char *)data_ov002_022cf0a8 + (player & 1) *
            (int)sizeof(Ov002Player));
    unsigned int i = 0;

    if (i < count) {
        Ov002CardWord *arr = (Ov002CardWord *)(((char *)&DUEL) + (player & 1) *
                (int)sizeof(Ov002Player) +
                0x5d0);
        do {
            int id = arr[i].id;
            if (Card_IsMonster(id) != 0) {
                if (func_ov002_021c3528(player, player, i) != 0) {
                    if (func_ov002_021c97ac(player, REMOVED, i) != 0) {
                        Ov002_AddToCardList(player, REMOVED, i);
                    }
                }
            }
            i++;
        } while (i < *(unsigned int *)(((char *)&DUEL) + (player & 1) * (int)sizeof(Ov002Player) +
                0x1c));
    }
}
