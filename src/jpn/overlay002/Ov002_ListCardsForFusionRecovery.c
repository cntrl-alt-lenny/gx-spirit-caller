#include "../game/ov002_effect_steps.h"

/* Accept any non-zero move mark, unlike the list restricted to mark 2. */
void Ov002_ListCardsForFusionRecovery(int player, int unusedCard, int unusedArg) {
    u32 i = 0;

    if (DUEL.players[player & 1].graveCount <= i) {
        return;
    }
    do {
        if (DUEL.players[player & 1].grave[i].moveMarks != 0) {
            Ov002_AddToCardList(player, GRAVE, i);
        }
        i++;
    } while (i < DUEL.players[player & 1].graveCount);
}
