#include "../game/ov002_effect_steps.h"

extern int data_ov002_022cf0a0[];

void Ov002_ListCardsForEntireOpponentGrave(int player, int unusedEffectId, int unusedFilter) {
    unsigned int i = 0;
    unsigned int p = 1 - player;
    unsigned int n = *(unsigned int *)((char *)data_ov002_022cf0a0 + (p & 1) *
            (int)sizeof(Ov002Player));

    if (i >= n) {
        return;
    }
    do {
        Ov002_AddToCardList(p, GRAVE, i);
        i++;
    } while (i < *(unsigned int *)(((char *)&DUEL) + (p & 1) * (int)sizeof(Ov002Player) + 0x14));
}
