#include "../game/ov002_effect_steps.h"

extern int Ov002_FindFreeSpellZone(int player);
extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);
extern int Ov002_IsSpellTrapSetBlocked(int cardId);

/* Lists the Spells with icon 5 in the Deck that may be set, if a back-row zone is free. */
void Ov002_ListCardsForSpellCalling(int player, int unusedEffectId, int unusedFilter) {
    u32 i;

    if (Ov002_FindFreeSpellZone(player) < 0) {
        return;
    }
    i = 0;
    if (i < DUEL.players[player & 1].deckCount) {
        do {
            int id = DUEL.players[player & 1].deck[i].id;

            if (Card_GetType(id) == CARD_TYPE_SPELL && Card_GetIcon(id) == 5 &&
                    Ov002_IsSpellTrapSetBlocked(id) == 0) {
                Ov002_AddToCardList(player, DECK, i);
            }
            i++;
        } while (i < DUEL.players[player & 1].deckCount);
    }
}
