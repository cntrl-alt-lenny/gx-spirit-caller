#include "game/ov002_duel.h"

typedef struct {
    u16 pad0;
    u16 flag : 1;
} Arg;

extern int func_ov002_021ca698(int, int);

int func_ov002_0220136c(Arg *p) {
    if (func_ov002_021ca698(p->flag, 0) && data_ov002_022cf16c.players[0].graveCount) {
        return 1;
    }
    if (func_ov002_021ca698(p->flag, 1) && data_ov002_022cf16c.players[1].graveCount) {
        return 1;
    }
    return 0;
}
