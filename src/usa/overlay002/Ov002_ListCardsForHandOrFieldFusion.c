#include "../game/ov002_effect_steps.h"

extern int Ov002_CanFuseFromHandOrField(int player, int id);
extern int func_ov002_021ca310(int, int);
extern int data_ov002_022cf0a4[];

void Ov002_ListCardsForHandOrFieldFusion(int player, int unusedEffectId, int unusedFilter) {
    int side = player & 1;
    unsigned int index = 0;
    unsigned int count = *(unsigned int *)((char *)data_ov002_022cf0a4 + side *
            (int)sizeof(Ov002Player));

    if (count > index) {
        Ov002CardWord *row = (Ov002CardWord *)(((char *)&DUEL) + side * (int)sizeof(Ov002Player) +
                0x3a0);
        char *base = ((char *)&DUEL) + side * (int)sizeof(Ov002Player);
        do {
            int id = row->id;
            if (Ov002_CanFuseFromHandOrField(player, id) != 0 && func_ov002_021ca310(player, id) != 0) {
                Ov002_AddToCardList(player, EXTRA_DECK, index);
            }
            index++;
            row++;
        } while (index < *(unsigned int *)(base + 0x18));
    }
}
