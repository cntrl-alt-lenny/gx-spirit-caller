#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int func_0202f418(int card);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void func_ov002_0225282c(int player, int unused1, int unused2) {
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = data_ov002_022cf08c.players[b0].deckCount;
    if (cnt > idx) {
        Ov002CardWord *row = data_ov002_022cf08c.players[b0].deck;
        Ov002Player *base = &data_ov002_022cf08c.players[b0];
        do {
            if (func_0202f418(row->id) != 0) {
                Ov002_AddToCardList(player, DECK, idx);
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
