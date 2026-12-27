#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern char data_ov002_022cf0a0[];

void func_ov002_02249ddc(int player, int unusedEffectId, int unusedFilter) {
    int side;
    unsigned int index;
    unsigned int count;

    side = player & 1;
    index = 0;
    count = *(unsigned int *)((char *)data_ov002_022cf0a0 + side * (int)sizeof(Ov002Player));

    if (count > index) {
        Ov002CardWord *row = (Ov002CardWord *)(((char *)&DUEL) + side * (int)sizeof(Ov002Player) +
                0x418);
        char *base = ((char *)&DUEL) + side * (int)sizeof(Ov002Player);
        do {
            if (Card_IsMonster(row->id) != 0) {
                if (row->battleDestructionMark) {
                    if (!row->fromEarlierTurn) {
                        Ov002_AddToCardList(player, GRAVE, index);
                    }
                }
            }
            index++;
            row++;
        } while (index < *(unsigned int *)(base + 0x14));
    }
}
