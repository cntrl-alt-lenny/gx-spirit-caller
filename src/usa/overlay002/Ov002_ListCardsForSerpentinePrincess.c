#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern u32 Card_GetLevel(int id);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);

/* Monsters up to level 3 in the deck that can be Special Summoned. A copy that Parasite Paracide has
 * marked for this player is left out. */
void Ov002_ListCardsForSerpentinePrincess(int player, int unusedCard, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].deckCount; i++) {
        Ov002CardWord *card = &DUEL.players[player & 1].deck[i];
        int id = card->id;

        if (Card_IsMonster(id) != 0 && (int)Card_GetLevel(id) <= 3 &&
                Ov002_CanSpecialSummonCard(player, id) != 0 &&
                Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                        COPY_AT(card)) == 0) {
            Ov002_AddToCardList(player, DECK, i);
        }
    }
}
