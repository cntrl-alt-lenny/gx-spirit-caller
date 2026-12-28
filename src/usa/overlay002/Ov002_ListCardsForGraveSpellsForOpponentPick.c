#include "../game/ov002_effect_steps.h"

extern u32 Card_GetType(int id);

/* The Spells in the graveyard of the player given as the filter, not of the one who chooses. */
void Ov002_ListCardsForGraveSpellsForOpponentPick(int unusedPlayer, int unusedEffectId,
        int gravePlayer) {
    u32 i;

    for (i = 0; i < DUEL.players[gravePlayer & 1].graveCount; i++) {
        if (Card_GetType(DUEL.players[gravePlayer & 1].grave[i].id) == CARD_TYPE_SPELL) {
            Ov002_AddToCardList(gravePlayer, GRAVE, i);
        }
    }
}
