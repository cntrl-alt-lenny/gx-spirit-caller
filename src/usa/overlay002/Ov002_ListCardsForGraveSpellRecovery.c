#include "../game/ov002_effect_steps.h"

extern int data_ov002_022cf0a0[];
extern unsigned int Card_GetType(int id);

void Ov002_ListCardsForGraveSpellRecovery(int player, int unusedEffectId, int unusedFilter) {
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
            if (Card_GetType(id) == CARD_TYPE_SPELL) {
                Ov002_AddToCardList(player, GRAVE, index);
            }
            index++;
            row++;
        } while (index < *(unsigned int *)(base + 0x14));
    }
}
