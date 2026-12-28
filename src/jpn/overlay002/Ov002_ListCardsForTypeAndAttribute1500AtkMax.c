#include "../game/ov002_effect_steps.h"

extern u32 Card_GetType(int id);
extern u32 Card_GetAttribute(int id);
extern int Card_GetAttackOrUnknown(int id);
extern int Card_IsMonster(int id);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);

/* Monsters in the player's deck with at most 1500 ATK and the type and attribute of the effect's own
 * card. Copies recorded under Parasite Paracide are left out. */
void Ov002_ListCardsForTypeAndAttribute1500AtkMax(int player, int effectId, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].deckCount; i++) {
        Ov002CardWord *card = &DUEL.players[player & 1].deck[i];
        int id = card->id;

        if (Card_IsMonster(id) != 0 && Card_GetAttackOrUnknown(id) <= 1500 &&
                Card_GetAttribute(id) == Card_GetAttribute(effectId) &&
                Card_GetType(id) == Card_GetType(effectId) &&
                Ov002_CanSpecialSummonCard(player, id) != 0 &&
                Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                        COPY(*card)) == 0) {
            Ov002_AddToCardList(player, DECK, i);
        }
    }
}
