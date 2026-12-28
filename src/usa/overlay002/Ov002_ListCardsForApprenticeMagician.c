#include "../game/ov002_field.h"

#define TYPE_SPELLCASTER 0x12       /* Inferred from the cards that ask for it. */

extern u32 Card_GetType(int id);
extern u32 Card_GetLevel(int id);
extern int Card_IsMonster(int id);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

/* Spellcasters of Level 2 or lower in the deck that pass the summon check. */
void Ov002_ListCardsForApprenticeMagician(int player, int unusedCard, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].deckCount; i++) {
        int id = DUEL.players[player & 1].deck[i].id;

        if (Card_IsMonster(id) && (int)Card_GetLevel(id) <= 2 &&
                Card_GetType(id) == TYPE_SPELLCASTER && Ov002_CanSpecialSummonCard(player, id)) {
            Ov002_AddToCardList(player, DECK, i);
        }
    }
}
