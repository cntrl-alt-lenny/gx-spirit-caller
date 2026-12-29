#include "../game/ov002_effect_steps.h"

void Ov002_ListCardsForEntireOpponentGrave(int player, int unusedEffectId, int unusedFilter) {
    unsigned int i = 0;
    unsigned int opponent = 1 - player;
    unsigned int count = gOv002_Duel.players[opponent & 1].graveCount;

    if (i >= count) {
        return;
    }
    do {
        Ov002_AddToCardList(opponent, GRAVE, i);
        i++;
    } while (i < ((Ov002Player *)((char *)&DUEL +
            (opponent & 1) * (int)sizeof(Ov002Player)))->graveCount);
}
