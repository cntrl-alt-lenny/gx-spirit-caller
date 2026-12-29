#include "../game/ov002_effect_steps.h"
#include "../game/card_data.h"
#include "../game/card_text.h"

/* List Ritual Monsters in the Deck. */
void Ov002_ListCardsForDeckRitualMonsters(int player, int unusedEffectId, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].deckCount; i++) {
        int id = DUEL.players[player & 1].deck[i].id;

        if (Card_IsMonster(id) != 0) {
            if (Card_GetFrame(id) == 2) {
                Ov002_AddToCardList(player, DECK, i);
            }
        }
    }
}
