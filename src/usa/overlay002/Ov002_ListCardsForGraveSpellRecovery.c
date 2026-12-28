#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetType(int id);

/* The Spell cards in the player's Grave. */
void Ov002_ListCardsForGraveSpellRecovery(int player, int unusedCard, int unusedFilter) {
    int side = player & 1;
    unsigned int index = 0;
    unsigned int count = DUEL.players[side].graveCount;

    if (count > index) {
        Ov002CardWord *card = DUEL.players[side].grave;
        Ov002Player *state = &DUEL.players[side];
        do {
            int id = card->id;
            if (Card_GetType(id) == CARD_TYPE_SPELL) {
                Ov002_AddToCardList(player, GRAVE, index);
            }
            index++;
            card++;
        } while (index < state->graveCount);
    }
}
