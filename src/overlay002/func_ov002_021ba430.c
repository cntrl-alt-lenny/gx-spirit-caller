#include "game/ov002_duel.h"

extern void func_ov002_021b91c4(int *dst, const int *src);
extern int func_ov002_021b91f8(int *a, int *b);
int func_ov002_021ba430(int player, int *value) {
    unsigned int index = 0;
    player &= 1;
    if (index < data_ov002_022cf16c.players[player].deckCount) {

        do {
            if (func_ov002_021b91f8((int *)&data_ov002_022cf16c.players[player].deck[index], value)) {
                --data_ov002_022cf16c.players[player].deckCount;
                if (index < data_ov002_022cf16c.players[player].deckCount) {
                    do {
                        func_ov002_021b91c4((int *)&data_ov002_022cf16c.players[player].deck[index], (int *)&data_ov002_022cf16c.players[player].deck[index + 1]);
                        ++index;
                    } while (index < data_ov002_022cf16c.players[player].deckCount);
                }
                return 1;
            }
            ++index;
        } while (index < data_ov002_022cf16c.players[player].deckCount);
    }
    return 0;
}
