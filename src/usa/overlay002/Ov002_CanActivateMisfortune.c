#include "../game/ov002_player_fields.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

typedef unsigned short u16;
typedef unsigned int   u32;

int Ov002_CanActivateMisfortune(Ov002Effect *self)
{
    if (self->event == EVENT_USE_SPELL_TRAP_TABLE)
        goto ret1;
    if ((gOv002_Duel.players[self->player & 1].slots[PLAYER_EFFECTS].flags >> 0x12) & 1)
        return 0;
ret1:
    return 1;
}
