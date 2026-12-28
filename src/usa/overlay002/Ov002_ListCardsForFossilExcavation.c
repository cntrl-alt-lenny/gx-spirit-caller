#include "../game/ov002_effect_steps.h"

enum { TYPE_DINOSAUR = 9 };     /* inferred from the cards that ask for it */

extern unsigned int Card_GetType(int id);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);

/* Lists the Dinosaurs in the player's grave that can be Special Summoned. */
void Ov002_ListCardsForFossilExcavation(int player, int unusedEffectId, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
        if (Card_GetType(DUEL.players[player & 1].grave[i].id) == TYPE_DINOSAUR &&
                Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
            Ov002_AddToCardList(player, GRAVE, i);
        }
    }
}
