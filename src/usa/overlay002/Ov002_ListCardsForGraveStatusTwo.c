#include "../game/ov002_effect_steps.h"

/* Lists the cards in the player's grave that went there as Fusion Material: unk15 is 2 for them,
 * as Ov002_ResolveFusionSummon and Ov002_CommandMoveCardFromSlot set it. */
void Ov002_ListCardsForGraveStatusTwo(int player, int unusedEffectId, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
        if (DUEL.players[player & 1].grave[i].unk15 == 2) {
            Ov002_AddToCardList(player, GRAVE, i);
        }
    }
}
