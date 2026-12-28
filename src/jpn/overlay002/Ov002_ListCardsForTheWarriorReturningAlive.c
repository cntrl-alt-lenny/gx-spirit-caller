#include "../game/ov002_effect_steps.h"

enum { TYPE_WARRIOR = 15 };

extern u32 Card_GetType(int id);

/* The Warriors in the player's grave. */
void Ov002_ListCardsForTheWarriorReturningAlive(int player, int unusedCard, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
        if (Card_GetType(DUEL.players[player & 1].grave[i].id) == TYPE_WARRIOR) {
            Ov002_AddToCardList(player, GRAVE, i);
        }
    }
}
