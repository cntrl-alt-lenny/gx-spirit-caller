#include "../game/ov002_effect_steps.h"

extern int data_ov002_022cf0a0[];
extern int Card_IsMonster(int id);

void Ov002_ListCardsForOpponentGraveMonsters(int player, int unusedEffectId, int unusedFilter) {
    unsigned int i = 0;
    Ov002CardWord *e;
    char *base;
    int p = 1 - player;
    int playerOffset = (p & 1) * (int)sizeof(Ov002Player);

    if (*(unsigned int *)((char *)data_ov002_022cf0a0 + playerOffset) > i) {
        base = ((char *)&DUEL) + playerOffset;
        e = (Ov002CardWord *)(base + 0x418);
        do {
            if (Card_IsMonster(e->id) != 0) {
                Ov002_AddToCardList(p, GRAVE, i);
            }
            i++;
            e++;
        } while (i < *(unsigned int *)(base + 0x14));
    }
}
