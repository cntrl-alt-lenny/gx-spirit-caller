#include "../game/ov002_duel.h"

struct Card { unsigned short pad; unsigned short player:1; unsigned short rest:15; };

int func_ov002_022871ac(struct Card *p) {
    if (data_ov002_022cf08c.phase == 5) {
        int i;

        for (i = 5; i <= 10; i++) {
            if (data_ov002_022cf08c.players[(1 - p->player) & 1].slots[i].card.id) {
                if ((data_ov002_022cf08c.players[(1 - p->player) & 1].slots[i].flags >> 20) & 1) return 1;
            }
        }
    }
    return 0;
}
