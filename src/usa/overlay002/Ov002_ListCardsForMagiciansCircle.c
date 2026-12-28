#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Card_GetAttackOrUnknown(int id);
extern unsigned int Card_GetType(int id);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);

/* List the Deck monsters of card type 18 with at most 2000 ATK that can be Special Summoned. */
void Ov002_ListCardsForMagiciansCircle(int player, int unusedCard, int unusedArg) {
    u32 i = 0;

    if (DUEL.players[player & 1].deckCount <= i) {
        return;
    }
    do {
        u32 id = DUEL.players[player & 1].deck[i].id;

        if (Card_IsMonster(id) != 0 && Card_GetAttackOrUnknown(id) <= 2000 &&
                Card_GetType(id) == 18) {
            if (Ov002_CanSpecialSummonCard(player, id) != 0) {
                Ov002_AddToCardList(player, DECK, i);
            }
        }
        i++;
    } while (i < DUEL.players[player & 1].deckCount);
}
