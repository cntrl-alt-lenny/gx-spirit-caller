#include "../game/ov002_duel.h"

extern void func_ov002_02253370(int player, int area, int index);

void func_ov002_0224a0fc(int player) {
    unsigned int i;

    i = 0;
    if (data_ov002_022cf08c.players[player & 1].deckCount > i) {
        do {
            func_ov002_02253370(player, 13, i);
            i++;
        } while (i < data_ov002_022cf08c.players[player & 1].deckCount);
    }
    i = 0;
    if (data_ov002_022cf08c.players[player & 1].graveCount > i) {
        do {
            func_ov002_02253370(player, 14, i);
            i++;
        } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
    }
}
