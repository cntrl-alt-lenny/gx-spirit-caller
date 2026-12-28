#include "../game/ov002_effect_steps.h"

enum { TYPE_DINOSAUR = 9 };     /* inferred from the cards that ask for it */

extern unsigned int Card_GetType(int id);

/* Lists the Dinosaurs in the player's grave. */
void Ov002_ListCardsForSurvivalInstinct(int player, int unusedEffectId, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
        if (Card_GetType(DUEL.players[player & 1].grave[i].id) == TYPE_DINOSAUR) {
            Ov002_AddToCardList(player, GRAVE, i);
        }
    }
}
