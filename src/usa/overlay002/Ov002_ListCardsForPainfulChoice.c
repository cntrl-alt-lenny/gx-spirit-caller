#include "../game/ov002_effect_steps.h"

extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);

#define CHOSEN_CARDS 5

/* With filter 0, lists the player's Deck except copies marked as planted Parasite Paracide. Otherwise
 * player is the one who answers, and is shown the five cards named in requestValues[1..5], found by
 * card ID in the other player's Deck. */
void Ov002_ListCardsForPainfulChoice(int player, int unusedEffectId, int filter) {
    if (filter != 0) {
        int i;
        int other = 1 - player;
        Ov002Player *owner = &DUEL.players[other & 1];

        for (i = 0; i < CHOSEN_CARDS; i++) {
            u32 j;

            for (j = 0; j < owner->deckCount; j++) {
                if (DUEL.requestValues[1 + i] == owner->deck[j].id) {
                    break;
                }
            }
            Ov002_AddToCardList(other, DECK, j);
        }
        return;
    }
    {
        Ov002CardWord *card;
        Ov002Player *owner;
        u32 i = 0;

        if (DUEL.players[player & 1].deckCount > i) {
            /* The offset is spelled out to keep the original's registers. */
            owner = (Ov002Player *)((char *)&DUEL + (int)sizeof(Ov002Player) * (player & 1));
            card = owner->deck;
            do {
                if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                            COPY_AT(card)) == 0) {
                    Ov002_AddToCardList(player, DECK, i);
                }
                i++;
                card++;
            } while (i < owner->deckCount);
        }
    }
}
