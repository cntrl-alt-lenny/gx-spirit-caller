#include "../game/ov002_effect.h"
#include "../game/ov002_field_counts.h"

typedef unsigned short u16;

int Ov002_CanActivateShareThePain(Ov002Effect *self) {
    if (self->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_CountTributableMonstersExcept(self->player, -1) == 0) {
            return 0;
        }
    }
    if (Ov002_CountTributableMonstersExcept(1 - self->player, -1) == 0) {
        return 0;
    }
    return 1;
}
