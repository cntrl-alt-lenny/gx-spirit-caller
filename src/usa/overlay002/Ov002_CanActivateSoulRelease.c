#include "../game/ov002_duel.h"

typedef struct {
    u16 pad0;
    u16 flag : 1;
} Arg;

extern int Ov002_CanRemoveFromGrave(int, int);

int Ov002_CanActivateSoulRelease(Arg *p) {
    if (Ov002_CanRemoveFromGrave(p->flag, 0) && data_ov002_022cf08c.players[0].graveCount) {
        return 1;
    }
    if (Ov002_CanRemoveFromGrave(p->flag, 1) && data_ov002_022cf08c.players[1].graveCount) {
        return 1;
    }
    return 0;
}
