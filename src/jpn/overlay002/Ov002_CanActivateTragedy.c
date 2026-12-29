#include "../game/ov002_effect.h"

int Ov002_CanActivateTragedy(Ov002Effect *self) {
    int b0;
    if (self->event != 11) goto ret0;
    b0 = self->player;
    if (self->eventPlayer != (1 - b0)) return 0;
    if (self->valueBit15 == 0) return 0;
    return self->valueBit14 != 0;
ret0:
    return 0;
}
