#include "../game/ov002_effect.h"

extern int Ov002_CanActivateSummonFromHandList(Ov002Effect *effect, Ov002Effect *context);

int Ov002_CanActivateHuntingInstinct(Ov002Effect *self, Ov002Effect *arg) {
    if (self->event == 8) {
        if (self->eventPlayer == self->player) return 0;
        return Ov002_CanActivateSummonFromHandList(self, arg);
    }
    return 0;
}
