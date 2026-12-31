#include "../game/ov002_effect.h"
#include "../game/ov002_activation_summon.h"

int Ov002_CanActivateHuntingInstinct(Ov002Effect *self, Ov002Effect *arg) {
    if (self->event == 8) {
        if (self->eventPlayer == self->player) {
            return 0;
        }
        return Ov002_CanActivateSummonFromHandList(self, arg);
    }
    return 0;
}
