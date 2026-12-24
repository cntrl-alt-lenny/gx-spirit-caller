#include "../game/ov002_duel.h"

extern void Ov002_AddToCardList(int player, int area, int index);

void func_ov002_0224a0fc(int player, int unused1, int unused2) {
    unsigned int i;

    i = 0;
    if (data_ov002_022cf08c.players[player & 1].deckCount > i) {
        do {
            Ov002_AddToCardList(player, 13, i);
            i++;
        } while (i < data_ov002_022cf08c.players[player & 1].deckCount);
    }
    i = 0;
    if (data_ov002_022cf08c.players[player & 1].graveCount > i) {
        do {
            Ov002_AddToCardList(player, 14, i);
            i++;
        } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
    }
}
