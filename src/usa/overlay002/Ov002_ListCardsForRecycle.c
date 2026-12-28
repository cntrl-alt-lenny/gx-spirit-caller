#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);

/* Every card in the player's graveyard that is not a monster. */
void Ov002_ListCardsForRecycle(int player, int unusedEffectId, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
        if (Card_IsMonster(DUEL.players[player & 1].grave[i].id) == 0) {
            Ov002_AddToCardList(player, GRAVE, i);
        }
    }
}
