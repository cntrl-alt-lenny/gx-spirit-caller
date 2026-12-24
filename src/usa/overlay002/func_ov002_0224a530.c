#include "../game/ov002_duel.h"

extern void Ov002_AddToCardList(int player, int kind, int idx);
void func_ov002_0224a530(int player, int unused, int card) {
    unsigned idx = 0;
    if (data_ov002_022cf08c.players[player & 1].handCount > idx) {
        Ov002CardWord *row = data_ov002_022cf08c.players[player & 1].hand;
        Ov002Player *base = &data_ov002_022cf08c.players[player & 1];
        do {
            if (card == row->id) Ov002_AddToCardList(player, 11, idx);
            idx++;
            row++;
        } while (idx < base->handCount);
    }
    idx = 0;
    if (data_ov002_022cf08c.players[player & 1].deckCount > idx) {
        Ov002CardWord *row = data_ov002_022cf08c.players[player & 1].deck;
        Ov002Player *base = &data_ov002_022cf08c.players[player & 1];
        do {
            if (card == row->id) Ov002_AddToCardList(player, 13, idx);
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
