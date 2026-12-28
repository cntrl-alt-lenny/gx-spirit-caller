#include "../game/ov002_field.h"
#include "game/card_ids.h"

extern int Card_IsMonster(int id);
extern int Card_GetAttackOrUnknown(int id);
extern int Card_IsGravekeeper(int id);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForGravekeepersUpTo1500Atk(int player, int unusedCard, int unusedFilter) {
    unsigned int i = 0;
    int id;
    Ov002CardWord *card;
    Ov002Player *owner;

    if (i < DUEL.players[player & 1].deckCount) {
        owner = &DUEL.players[player & 1];
        card = owner->deck;
        do {
            id = card->id;
            if (Card_IsMonster(id) != 0 && Card_GetAttackOrUnknown(id) <= 1500 &&
                Card_IsGravekeeper(id) != 0 && Ov002_CanSpecialSummonCard(player, id) != 0) {
                if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                        COPY_AT(card)) == 0) {
                    Ov002_AddToCardList(player, DECK, i);
                }
            }
            i++;
            card++;
        } while (i < owner->deckCount);
    }
}
