#include "../game/ov002_player_fields.h"
#include "../game/ov002_effect_steps.h"
#include "../game/card_text.h"

extern unsigned int Card_GetType(int id);

/* declaredKind: 0 lists the monsters of the Deck, except copies marked by Parasite Paracide, 1 the
 * Spells, 2 the Traps. */
void Ov002_ListCardsForDeclaredDeckKind(int player, int unusedCard, int declaredKind) {
    switch (declaredKind) {
    case 0: {
        int side = player & 1;
        unsigned int i = 0;
        int offset = side * (int)sizeof(Ov002Player);
        Ov002CardWord *card;
        Ov002Player *row;
        /* Keep the byte offset for deckCount to match the indexed load. */
        if (*(unsigned int *)((char *)gOv002_Duel_DeckCount + offset) > i) {
            row = &DUEL.players[side];
            card = row->deck;
            do {
                if (Card_IsMonster(card->id) != 0) {
                    if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                            COPY(*card)) == 0) {
                        Ov002_AddToCardList(player, DECK, i);
                    }
                }
                i++;
                card++;
            } while (i < row->deckCount);
        }
        break;
    }
    case 1: {
        int side = player & 1;
        int offset = side * (int)sizeof(Ov002Player);
        Ov002CardWord *card;
        Ov002Player *row;
        unsigned int i = 0;
        if (*(unsigned int *)((char *)gOv002_Duel_DeckCount + offset) > i) {
            row = &DUEL.players[side];
            card = row->deck;
            do {
                if (Card_GetType(card->id) == CARD_TYPE_SPELL) {
                    Ov002_AddToCardList(player, DECK, i);
                }
                i++;
                card++;
            } while (i < row->deckCount);
        }
        break;
    }
    case 2: {
        int side = player & 1;
        int offset = side * (int)sizeof(Ov002Player);
        Ov002CardWord *card;
        Ov002Player *row;
        unsigned int i = 0;
        if (*(unsigned int *)((char *)gOv002_Duel_DeckCount + offset) > i) {
            row = &DUEL.players[side];
            card = row->deck;
            do {
                if (Card_GetType(card->id) == CARD_TYPE_TRAP) {
                    Ov002_AddToCardList(player, DECK, i);
                }
                i++;
                card++;
            } while (i < row->deckCount);
        }
        break;
    }
    }
}
