#include "../game/ov002_effect_choices.h"
#include "game/card_ids.h"

extern int Card_IsMonster(int id);
extern int Card_CanSpecialSummonByEffect(int a);
extern int Card_AllowsFusionSummon(int a0);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);

/* List the monsters in the hand, deck and Fusion Deck that can be summoned. A copy recorded for
 * Parasite Paracide is left out of the deck's. */
void Ov002_ListCardsForCathedralOfNobles(int player, int unusedCard, int unusedFilter) {
    u32 i = 0;

    if (DUEL.players[player & 1].handCount > i) {
        Ov002CardWord *card = DUEL.players[player & 1].hand;
        Ov002Player *owner = &DUEL.players[player & 1];

        do {
            int id = card->id;

            if (Card_IsMonster(id) != 0 && Ov002_CanSpecialSummonCard(player, id) != 0) {
                Ov002_AddToCardList(player, HAND, i);
            }
            i++;
            card++;
        } while (i < owner->handCount);
    }
    i = 0;
    if (DUEL.players[player & 1].deckCount > i) {
        int id;
        Ov002CardWord *card = DUEL.players[player & 1].deck;
        Ov002Player *owner = &DUEL.players[player & 1];

        do {
            id = card->id;
            if (Card_IsMonster(id) != 0 && Ov002_CanSpecialSummonCard(player, id) != 0) {
                if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                        COPY_AT(card)) == 0) {
                    Ov002_AddToCardList(player, DECK, i);
                }
            }
            i++;
            card++;
        } while (i < owner->deckCount);
    }
    i = 0;
    if (DUEL.players[player & 1].extraCount > i) {
        Ov002CardWord *card = DUEL.players[player & 1].extra;
        Ov002Player *owner = &DUEL.players[player & 1];

        do {
            int id = card->id;

            if (Card_CanSpecialSummonByEffect(id) != 0 && Card_AllowsFusionSummon(id) != 0 &&
                    Ov002_IsSummonTypeAndAttributeAllowed(player, id) != 0) {
                Ov002_AddToCardList(player, EXTRA_DECK, i);
            }
            i++;
            card++;
        } while (i < owner->extraCount);
    }
}
