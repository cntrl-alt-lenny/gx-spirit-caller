#include "../game/ov002_duel.h"

extern int func_0202e5b8(int id);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void func_ov002_0224d7cc(int player, int unused1, int unused2) {
    int side = player & 1;
    unsigned int idx = 0;
    unsigned int count = data_ov002_022cf08c.players[side].deckCount;
    if (count > idx) {
        Ov002CardWord *row = data_ov002_022cf08c.players[side].deck;
        Ov002Player *base = &data_ov002_022cf08c.players[side];
        do {
            if (func_0202e5b8(row->id)) {
                Ov002_AddToCardList(player, 13, idx);
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
