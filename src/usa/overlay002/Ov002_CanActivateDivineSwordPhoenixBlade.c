#include "../game/ov002_duel.h"

typedef struct {
    unsigned short f0;
    unsigned short b0   : 1;
    unsigned short _pad : 15;
} S0220b634;

extern int Ov002_FindLastInGraveById(int player, int arg1);
extern int Ov002_CanRemoveFromGrave(int arg0, int arg1);
extern int Ov002_CountListableCards(int player, unsigned short card, int filter);

int Ov002_CanActivateDivineSwordPhoenixBlade(S0220b634 *self, int arg1) {
    if (arg1 != 0) {
        return 0;
    }
    if (data_ov002_022cf08c.turnPlayer != self->b0) {
        return 0;
    }
    if (data_ov002_022cf08c.phase != 2 && data_ov002_022cf08c.phase != 4) {
        return 0;
    }
    if (Ov002_FindLastInGraveById(self->b0, self->f0) < 0) {
        return 0;
    }
    if (Ov002_CanRemoveFromGrave(self->b0, self->b0) == 0) {
        return 0;
    }
    return Ov002_CountListableCards(self->b0, self->f0, 0) >= 2;
}
