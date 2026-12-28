#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);

/* The monsters in the player's grave. */
void Ov002_ListCardsForPotOfAvarice(int player, int unusedCard, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
        if (Card_IsMonster(DUEL.players[player & 1].grave[i].id) != 0) {
            Ov002_AddToCardList(player, GRAVE, i);
        }
    }
}
