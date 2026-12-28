#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);

/* The monsters in both Graves that were destroyed and are not from an earlier turn, the player's
 * own first. */
void Ov002_ListCardsForReturnSoul(int player, int unusedCard, int unusedFilter) {
    unsigned int j;
    int i;
    int owner;
    Ov002CardWord *card;
    Ov002Player *state;
    for (i = 0; i < 2; i++) {
        owner = player ^ i;
        state = &DUEL.players[owner & 1];
        j = 0;
        if (j < state->graveCount) {
            card = state->grave;
            do {
                if (Card_IsMonster(card->id) != 0 && card->fromEarlierTurn == 0 &&
                        card->destroyed != 0) {
                    Ov002_AddToCardList(owner, GRAVE, j);
                }
                j++;
                card++;
            } while (j < state->graveCount);
        }
    }
}
