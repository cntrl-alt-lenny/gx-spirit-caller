#include "../game/ov002_player_fields.h"
#include "../game/ov002_effect_steps.h"
#include "../game/card_text.h"

extern unsigned int Card_GetType(int id);

/* declaredKind: 0 lists the monsters of the Deck, except copies marked by Parasite Paracide, 1 the
 * Spells, 2 the Traps. */
void Ov002_ListCardsForDeclaredDeckKind(int player, int unusedCard, int declaredKind) {
    unsigned int i;

    switch (declaredKind) {
    case 0: {
        for (i = 0; i < DUEL.players[player & 1].deckCount; i++) {
            if (Card_IsMonster(DUEL.players[player & 1].deck[i].id) != 0) {
                if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                        COPY(DUEL.players[player & 1].deck[i])) == 0) {
                    Ov002_AddToCardList(player, DECK, i);
                }
            }
        }
        break;
    }
    case 1: {
        for (i = 0; i < DUEL.players[player & 1].deckCount; i++) {
            if (Card_GetType(DUEL.players[player & 1].deck[i].id) == CARD_TYPE_SPELL) {
                Ov002_AddToCardList(player, DECK, i);
            }
        }
        break;
    }
    case 2: {
        for (i = 0; i < DUEL.players[player & 1].deckCount; i++) {
            if (Card_GetType(DUEL.players[player & 1].deck[i].id) == CARD_TYPE_TRAP) {
                Ov002_AddToCardList(player, DECK, i);
            }
        }
        break;
    }
    }
}
