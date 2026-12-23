#include "../game/ov002_duel.h"

extern int func_ov002_021b3f74(int a0, int a1, int a2, int a3);

int func_ov002_021ec29c(unsigned short *a0, int a1, int a2) {

    if (a2 >= 5) {
        return 0;
    }
    if (data_ov002_022cf08c.players[a1 & 1].slots[a2].card.id == 0) {
        return 0;
    }
    if (data_ov002_022cf08c.players[a1 & 1].slots[a2].active == 0) {
        return 0;
    }
    return func_ov002_021b3f74(a1, a2, *a0, 4) != 0;
}
