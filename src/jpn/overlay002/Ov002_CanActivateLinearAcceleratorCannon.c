#include "../game/ov002_player_fields.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

int Ov002_CanActivateLinearAcceleratorCannon(Ov002Effect *self) {
    unsigned int w;
    if (self->event == EVENT_USE_SPELL_TRAP_TABLE) return 0;
    /* The original repeats the test even though the first one already returned. */
    if (self->event == EVENT_USE_SPELL_TRAP_TABLE) goto ret1;
    w = gOv002_Duel.players[self->player & 1].slots[PLAYER_EFFECTS].flags;
    if ((w >> 26) & 1) return 0;
ret1:
    return 1;
}
