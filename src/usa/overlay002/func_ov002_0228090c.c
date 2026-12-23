#include "../game/ov002_duel.h"

struct Info { int pad[5]; int atk; int def; int rest[4]; };

extern void func_ov002_0227afa0(int player, int slot, struct Info *info);

static inline int max(int a, int b) {
    return a > b ? a : b;
}

void func_ov002_0228090c(int player, int *out1, int *out2, int flag) {
    struct Info info;
    int i;

    *out1 = *out2 = 0;
    for (i = 0; i < 5; i++) {
        if (data_ov002_022cf08c.players[player & 1].slots[i].card.id && (data_ov002_022cf08c.players[player & 1].slots[i].active || !flag)) {
            func_ov002_0227afa0(player, i, &info);
            *out1 = max(*out1, info.atk);
            *out2 = max(*out2, info.def);
        }
    }
}
