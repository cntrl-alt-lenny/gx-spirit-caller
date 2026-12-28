#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);

/* The Deck monsters, without the copies recorded under Parasite Paracide's effect key. */
void Ov002_ListCardsForFoolishBurial(int player, int unusedCard, int unusedFilter) {
    int side = player & 1;
    unsigned int index = 0;
    if (DUEL.players[side].deckCount > index) {
        Ov002CardWord *card = DUEL.players[side].deck;
        Ov002Player *state = &DUEL.players[side];
        do {
            if (Card_IsMonster(card->id) != 0) {
                if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                        COPY_AT(card)) == 0) {
                    Ov002_AddToCardList(player, DECK, index);
                }
            }
            index++;
            card++;
        } while (index < state->deckCount);
    }
}
