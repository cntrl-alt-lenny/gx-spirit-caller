#include "../game/ov002_duel.h"

extern int Card_HasSameName(int, int);
extern int Ov002_CountActiveCardsOf(int, int, int);
extern int Ov002_CountActiveCards(int);
extern int func_ov002_021c3304(int, int, int);
extern int func_ov002_021ca360(int, int);
extern void Ov002_AddToCardList(int, int, int);
void Ov002_ListCardsForInfernoRecklessSummon(int player, int unused, int card) {
    unsigned int i = 0;
    if (data_ov002_022cf08c.players[player & 1].deckCount > i) {
        Ov002CardWord *e = data_ov002_022cf08c.players[player & 1].deck;
        Ov002Player *base = &data_ov002_022cf08c.players[player & 1];
        do {
            if (Card_HasSameName(e->id, card) != 0 && func_ov002_021ca360(player, card) != 0)
                Ov002_AddToCardList(player, 13, i);
            i++;
            e++;
        } while (i < base->deckCount);
    }
    if (Ov002_CountActiveCards(0x159d) == 0 || Ov002_CountActiveCardsOf(player, 0x158b, -1) != 0) {
        i = 0;
        if (data_ov002_022cf08c.players[player & 1].graveCount > i) {
            Ov002CardWord *e = data_ov002_022cf08c.players[player & 1].grave;
            Ov002Player *base = &data_ov002_022cf08c.players[player & 1];
            do {
                if (Card_HasSameName(e->id, card) != 0 && func_ov002_021c3304(player, player, i) != 0)
                    Ov002_AddToCardList(player, 14, i);
                i++;
                e++;
            } while (i < base->graveCount);
        }
    }
    i = 0;
    if (data_ov002_022cf08c.players[player & 1].handCount > i) {
        Ov002CardWord *e = data_ov002_022cf08c.players[player & 1].hand;
        Ov002Player *base = &data_ov002_022cf08c.players[player & 1];
        do {
            if (Card_HasSameName(e->id, card) != 0 && func_ov002_021ca360(player, card) != 0)
                Ov002_AddToCardList(player, 11, i);
            i++;
            e++;
        } while (i < base->handCount);
    }
}
