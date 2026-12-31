#include "../game/ov002_effect.h"

int Ov002_CanActivateTragedy(Ov002Effect *self) {
    if (self->event == 11) {
        int player = self->player;

        if (self->eventPlayer != 1 - player) {
            return 0;
        }
        if (self->valueBit15 == 0) {
            return 0;
        }
        return self->valueBit14 != 0;
    }
    return 0;
}
