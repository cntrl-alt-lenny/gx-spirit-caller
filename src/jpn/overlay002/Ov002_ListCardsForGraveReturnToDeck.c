#include "../game/ov002_effect_steps.h"

void Ov002_ListCardsForGraveReturnToDeck(int player, int unusedEffectId, int unusedFilter) {
    unsigned int idx = 0;
    int side = player & 1;

    if (DUEL.players[side].graveCount > idx) {
        do {
            Ov002_AddToCardList(player, GRAVE, idx);
            idx++;
        } while (idx < DUEL.players[side].graveCount);
    }
}
