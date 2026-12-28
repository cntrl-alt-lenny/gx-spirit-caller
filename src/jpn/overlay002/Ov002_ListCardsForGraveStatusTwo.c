#include "../game/ov002_effect_steps.h"

/* Fusion materials sent to the Graveyard carry move mark 2. */
void Ov002_ListCardsForGraveStatusTwo(int player, int unusedEffectId, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
        if (DUEL.players[player & 1].grave[i].moveMarks == 2) {
            Ov002_AddToCardList(player, GRAVE, i);
        }
    }
}
