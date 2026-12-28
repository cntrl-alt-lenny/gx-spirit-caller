#include "../game/ov002_effect_steps.h"

extern char gOv002_Duel_GraveCount[];

void Ov002_ListCardsForEntireOpponentGrave(int player, int unusedEffectId, int unusedFilter) {
    unsigned int i = 0;
    unsigned int opponent = 1 - player;
    unsigned int count = *(unsigned int *)(gOv002_Duel_GraveCount + (opponent & 1) *
            (int)sizeof(Ov002Player));

    if (i >= count) {
        return;
    }
    do {
        Ov002_AddToCardList(opponent, GRAVE, i);
        i++;
    } while (i < ((Ov002Player *)((char *)&DUEL +
            (opponent & 1) * (int)sizeof(Ov002Player)))->graveCount);
}
