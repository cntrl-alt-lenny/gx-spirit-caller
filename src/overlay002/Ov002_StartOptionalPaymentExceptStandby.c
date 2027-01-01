#include "game/ov002_effect.h"
#include "game/ov002_turn.h"
#include "game/ov002_start_effect.h"

int Ov002_StartOptionalPaymentExceptStandby(Ov002Effect *self, Ov002Effect *arg) {
    if (self->event == EVENT_STANDBY) {
        return 1;
    }
    return Ov002_StartOptionalLifePointCost(self, arg);
}
