#include "../game/ov002_duel.h"

struct F02202240_Self {
    unsigned short f0;
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};

extern int Card_GetType(int id);

int Ov002_CanActivateGraverobber(struct F02202240_Self *self) {
    unsigned int i = 0;
    if (i < data_ov002_022cf08c.players[(1 - self->bit0) & 1].graveCount) {
        do {
            Ov002CardWord *e = data_ov002_022cf08c.players[(1 - self->bit0) & 1].grave;
            if (Card_GetType((unsigned short)e[i].id) == 0x16) {
                return 1;
            }
            i++;
        } while (i < data_ov002_022cf08c.players[(1 - self->bit0) & 1].graveCount);
    }
    return 0;
}
