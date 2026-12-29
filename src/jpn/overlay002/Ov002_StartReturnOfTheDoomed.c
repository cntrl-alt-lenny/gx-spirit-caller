#include "../game/ov002_effect.h"
#include "../game/ov002_request.h"

int Ov002_StartReturnOfTheDoomed(Ov002Effect *self) {
    if (self->event != EVENT_USE_SPELL_TRAP_TABLE) {
        Ov002_RequestDiscardAsCost(self->player, 1, 1, 0);
    }
    return 1;
}
