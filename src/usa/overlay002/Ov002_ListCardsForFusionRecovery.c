#include "../game/ov002_effect_steps.h"

/* List the Graveyard cards whose unk15 bits are not zero. */
void Ov002_ListCardsForFusionRecovery(int player, int unusedCard, int unusedArg) {
    u32 i = 0;

    if (DUEL.players[player & 1].graveCount <= i) {
        return;
    }
    do {
        if (DUEL.players[player & 1].grave[i].unk15 != 0) {
            Ov002_AddToCardList(player, GRAVE, i);
        }
        i++;
    } while (i < DUEL.players[player & 1].graveCount);
}
