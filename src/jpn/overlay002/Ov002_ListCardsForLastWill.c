#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Card_GetAttackOrUnknown(int id);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);

/* Lists the monsters in the player's deck with at most 1500 ATK that can be Special Summoned.
 * A copy recorded in the player's effects for Parasite Paracide is left out. */
void Ov002_ListCardsForLastWill(int player, int unusedEffectId, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].deckCount; i++) {
        Ov002CardWord *card = &DUEL.players[player & 1].deck[i];
        int id = card->id;

        if (Card_IsMonster(id) != 0 && Card_GetAttackOrUnknown(id) <= 1500 &&
                Ov002_CanSpecialSummonCard(player, id) != 0) {
            if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                    COPY_AT(card)) == 0) {
                Ov002_AddToCardList(player, DECK, i);
            }
        }
    }
}
