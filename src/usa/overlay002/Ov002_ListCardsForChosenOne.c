#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForChosenOne(int player, int unusedCard, int unusedFilter) {
    int i;
    int opponent = 1 - player;

    for (i = 0; i < 3; i++) {
        Ov002_AddToCardList(opponent, HAND, gOv002_Duel.requestValues[i + 1]);
    }
}
