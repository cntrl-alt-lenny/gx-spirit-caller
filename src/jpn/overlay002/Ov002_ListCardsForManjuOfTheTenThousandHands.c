#include "../game/ov002_effect_steps.h"

enum { FRAME_RITUAL = 2, ICON_RITUAL = 6 };

extern int Card_GetFrame(int id);
extern u32 Card_GetIcon(int id);

/* Ritual Monsters and Ritual Spells in the player's deck. */
void Ov002_ListCardsForManjuOfTheTenThousandHands(int player, int unusedEffectId,
        int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].deckCount; i++) {
        int id = DUEL.players[player & 1].deck[i].id;

        if (Card_GetFrame(id) == FRAME_RITUAL || Card_GetIcon(id) == ICON_RITUAL) {
            Ov002_AddToCardList(player, DECK, i);
        }
    }
}
