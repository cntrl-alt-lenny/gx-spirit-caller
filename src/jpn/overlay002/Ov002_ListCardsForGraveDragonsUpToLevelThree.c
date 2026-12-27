#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetLevel(int id);

void Ov002_ListCardsForGraveDragonsUpToLevelThree(int player, int unusedEffectId,
        int unusedFilter) {
    int side = player & 1;
    unsigned int index = 0;
    unsigned int count = DUEL.players[side].graveCount;

    if (count > index) {
        Ov002CardWord *row = DUEL.players[side].grave;
        Ov002Player *base = &DUEL.players[side];
        do {
            int id = row->id;
            if (Card_GetType(id) == 1 && (int)Card_GetLevel(id) <= 3) {
                Ov002_AddToCardList(player, GRAVE, index);
            }
            index++;
            row++;
        } while (index < base->graveCount);
    }
}
