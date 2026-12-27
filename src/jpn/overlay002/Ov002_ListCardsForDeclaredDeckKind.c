#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetType(int id);
extern int Card_IsMonster(int id);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern char data_ov002_022cf09c[];

void Ov002_ListCardsForDeclaredDeckKind(int player, int unusedEffectId, int filter) {
    switch (filter) {
    case 0: {
        int side = player & 1;
        unsigned int i = 0;
        int offset = side * (int)sizeof(Ov002Player);
        Ov002CardWord *p;
        Ov002Player *base;
        if (*(unsigned int *)(data_ov002_022cf09c + offset) > i) {
            base = &DUEL.players[side];
            p = base->deck;
            do {
                if (Card_IsMonster(p->id) != 0) {
                    if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                            p->index * 2 +
                            p->player) == 0) {
                        Ov002_AddToCardList(player, DECK, i);
                    }
                }
                i++;
                p++;
            } while (i < base->deckCount);
        }
        break;
    }
    case 1: {
        int side = player & 1;
        int offset = side * (int)sizeof(Ov002Player);
        Ov002CardWord *p;
        Ov002Player *base;
        unsigned int i = 0;
        if (*(unsigned int *)(data_ov002_022cf09c + offset) > i) {
            base = &DUEL.players[side];
            p = base->deck;
            do {
                if (Card_GetType(p->id) == CARD_TYPE_SPELL) {
                    Ov002_AddToCardList(player, DECK, i);
                }
                i++;
                p++;
            } while (i < base->deckCount);
        }
        break;
    }
    case 2: {
        int side = player & 1;
        int offset = side * (int)sizeof(Ov002Player);
        Ov002CardWord *p;
        Ov002Player *base;
        unsigned int i = 0;
        if (*(unsigned int *)(data_ov002_022cf09c + offset) > i) {
            base = &DUEL.players[side];
            p = base->deck;
            do {
                if (Card_GetType(p->id) == CARD_TYPE_TRAP) {
                    Ov002_AddToCardList(player, DECK, i);
                }
                i++;
                p++;
            } while (i < base->deckCount);
        }
        break;
    }
    }
}
