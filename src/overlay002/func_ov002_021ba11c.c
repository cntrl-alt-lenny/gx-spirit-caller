#include "game/ov002_duel.h"

extern void func_ov002_021b91c4(int *dst, const int *src);
void func_ov002_021ba11c(int player, const int *value) {
    int i;
    player &= 1;
    for (i = data_ov002_022cf16c.players[player].deckCount; i > 0; i--) {
        func_ov002_021b91c4((int *)&data_ov002_022cf16c.players[player].deck[i], (int *)&data_ov002_022cf16c.players[player].deck[i - 1]);
    }
    data_ov002_022cf16c.players[player].deckCount++;
    func_ov002_021b91c4((int *)data_ov002_022cf16c.players[player].deck, value);
}
