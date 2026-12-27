#include "../game/ov002_effect_steps.h"

extern int data_ov002_022cf0a0[];
extern int Card_IsMonster(int id);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);

void Ov002_ListCardsForOwnGraveRevival(int player, int unusedEffectId, int unusedFilter) {
    int side = player & 1;
    unsigned int index = 0;
    unsigned int count = *(unsigned int *)((char *)data_ov002_022cf0a0 + side *
            (int)sizeof(Ov002Player));

    if (count > index) {
        Ov002CardWord *row = (Ov002CardWord *)(((char *)&DUEL) + side * (int)sizeof(Ov002Player) +
                0x418);
        char *base = ((char *)&DUEL) + side * (int)sizeof(Ov002Player);
        do {
            int id = row->id;
            if (Card_IsMonster(id) != 0 && func_ov002_021c3304(player, player, index) != 0) {
                Ov002_AddToCardList(player, GRAVE, index);
            }
            index++;
            row++;
        } while (index < *(unsigned int *)(base + 0x14));
    }
}
