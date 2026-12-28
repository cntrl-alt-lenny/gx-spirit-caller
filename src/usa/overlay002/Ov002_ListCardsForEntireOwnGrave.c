#include "../game/ov002_effect_steps.h"

void Ov002_ListCardsForEntireOwnGrave(int player, int unusedCard, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
        Ov002_AddToCardList(player, GRAVE, i);
    }
}
