#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateOnceInAttackWithFlag19Clear(Ov002Effect *a, Ov002Effect *b)
{
    u32 side = a->player & 1;

    if ((gOv002_Duel.players[side].slots[PLAYER_EFFECTS].flags >> 0x13) & 1) {
        return 0;
    }
    if (gOv002_Duel.players[side].slots[a->slot].value != 0) {
        return 0;
    }
    return Ov002_CanActivateOncePerTurn(a, b);
}
