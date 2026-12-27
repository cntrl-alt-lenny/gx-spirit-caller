#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Ov002_CardHasAttribute(int, int);
extern int Ov002_GoesToGrave(int);

void Ov002_ListCardsForLightMonsterHandCost(int player, int unusedEffectId, int filter) {
    int side = player & 1;
    int offset = side * (int)sizeof(Ov002Player);
    Ov002CardWord *row = (Ov002CardWord *)(offset + (int)&DUEL);

    row = (Ov002CardWord *)((char *)row + 0x120);
    unsigned int id = row[filter].id;

    if (Card_IsMonster(id) != 0) {
        if (Ov002_CardHasAttribute(id, 1) != 0) {
            if (Ov002_GoesToGrave(COPY(row[filter])) != 0) {
                Ov002_AddToCardList(player, HAND, filter);
            }
        }
    }
}
