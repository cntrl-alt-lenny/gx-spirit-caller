#include "../game/ov002_effect.h"

int Ov002_CanActivateTheLawOfTheNormal(Ov002Effect *self) {
    if (self->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_CountFittingSlotsOf(self, self->player) != 5) {
            return 0;
        }
    }
    return 2;
}
