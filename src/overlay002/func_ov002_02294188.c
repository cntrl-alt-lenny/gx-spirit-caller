#include "game/ov002_duel.h"

struct Flags { unsigned short bit0:1; unsigned short rest:15; };
struct Self { unsigned short pad; struct Flags f2; };

extern int func_ov002_0227c678(unsigned int side, int mode, int id);
extern int func_ov002_022815a4(unsigned int id, int mode);
int func_ov002_02294188(struct Self *self) {
    int i;
    unsigned int id;
    i=0;
    if (i < data_ov002_022cf16c.players[self->f2.bit0 & 1].handCount) {
        do {
            id = data_ov002_022cf16c.players[self->f2.bit0 & 1].hand[i].id;
            if (func_ov002_0227c678(self->f2.bit0, 1, (unsigned short)id)) return 0;
            if (func_ov002_022815a4(id, 0)) return 0;
            i++;
        } while (i < data_ov002_022cf16c.players[self->f2.bit0 & 1].handCount);
    }
    i=0;
    if (i < data_ov002_022cf16c.players[self->f2.bit0 & 1].graveCount) {
        do {
            id = data_ov002_022cf16c.players[self->f2.bit0 & 1].grave[i].id;
            if (func_ov002_022815a4(id, 0)) return 1;
            i++;
        } while (i < data_ov002_022cf16c.players[self->f2.bit0 & 1].graveCount);
    }
    return 0;
}
