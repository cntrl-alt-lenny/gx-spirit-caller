#include "game/ov002_effect.h"
#include "game/ov002_turn.h"
#include "game/ov002_leave_field.h"

/* In the Standby Phase the card itself is the tribute. */
int Ov002_StartJigenBakudan(Ov002Effect *effect) {
    if (effect->event == EVENT_STANDBY) {
        Ov002_TributeOwnSlot(effect->player, effect->slot);
    }
    return 1;
}
