#include "game/ov002_areas.h"
#include "game/ov002_duel.h"

extern int func_0202e60c(int card);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void func_ov002_0224d8b4(int player, int unused1, int unused2) {
    int side = player & 1;
    unsigned int idx = 0;
    unsigned int count = data_ov002_022cf16c.players[side].deckCount;
    if (count > idx) {
        Ov002CardWord *row = data_ov002_022cf16c.players[side].deck;
        Ov002Player *base = &data_ov002_022cf16c.players[side];
        do {
            if (func_0202e60c(row->id)) {
                Ov002_AddToCardList(player, DECK, idx);
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
