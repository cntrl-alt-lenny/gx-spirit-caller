#include "../game/ov002_effect.h"
#include "../game/ov002_costs.h"

typedef unsigned short u16;
int Ov002_CanActivateReturnOfTheDoomed(Ov002Effect *self) {
    if (self->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_HasSendableHandCost(self->player, 1, self->copy, 1, 0) == 0) {
            return 0;
        }
    }
    return 1;
}
