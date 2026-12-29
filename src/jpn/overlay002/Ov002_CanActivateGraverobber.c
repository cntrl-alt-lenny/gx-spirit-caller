#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);

int Ov002_CanActivateGraverobber(Ov002Effect *self) {
    unsigned int i = 0;
    if (i < gOv002_Duel.players[(1 - self->player) & 1].graveCount) {
        do {
            Ov002CardWord *e = gOv002_Duel.players[(1 - self->player) & 1].grave;
            if (Card_GetType((unsigned short)e[i].id) == 0x16) {
                return 1;
            }
            i++;
        } while (i < gOv002_Duel.players[(1 - self->player) & 1].graveCount);
    }
    return 0;
}
