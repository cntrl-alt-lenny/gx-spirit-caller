#include "../game/ov002_effect_choices.h"
#include "game/card_ids.h"

extern u32 Card_GetLevel(int id);
extern int Card_IsMonster(int id);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);

/* List the Level 4 monsters in the deck that can be summoned, except a copy recorded for Parasite
 * Paracide. */
void Ov002_ListCardsForRopeOfSpirit(int player, int unusedCard, int unusedFilter) {
    u32 deckIndex = 0;
    int id;
    Ov002CardWord *card;

    if (DUEL.players[player & 1].deckCount <= deckIndex) {
        return;
    }
    card = DUEL.players[player & 1].deck;
    do {
        id = card->id;
        if (Card_IsMonster(id) != 0 && Card_GetLevel(id) == 4 &&
                Ov002_CanSpecialSummonCard(player, id) != 0 &&
                Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                COPY_AT(card)) == 0) {
            Ov002_AddToCardList(player, DECK, deckIndex);
        }
        deckIndex++;
        card++;
    } while (deckIndex < DUEL.players[player & 1].deckCount);
}
