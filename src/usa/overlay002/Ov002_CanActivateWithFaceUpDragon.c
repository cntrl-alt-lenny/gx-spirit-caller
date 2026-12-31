#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_field_counts.h"

typedef unsigned short u16;
int Ov002_CanActivateWithFaceUpDragon(Ov002Effect *self) {
    if (self->event == EVENT_USE_SPELL_TRAP_TABLE) {
        return 1;
    }
    return Ov002_CountFaceUpMonstersOfType(self->player, 1) > 0;
}
