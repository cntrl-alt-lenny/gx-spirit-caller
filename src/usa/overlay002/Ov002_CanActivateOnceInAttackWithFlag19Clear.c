#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

typedef struct {
    u16 pad;
    u16 side : 1;
    u16 slot : 5;
} Arg;

struct Ov002Effect;
extern int Ov002_CanActivateOncePerTurn(Arg *effect, struct Ov002Effect *b);

int Ov002_CanActivateOnceInAttackWithFlag19Clear(Arg *a, struct Ov002Effect *b)
{
    u32 side = a->side & 1;

    if ((gOv002_Duel.players[side].slots[PLAYER_EFFECTS].flags >> 0x13) & 1) {
        return 0;
    }
    if (gOv002_Duel.players[side].slots[a->slot].value != 0) {
        return 0;
    }
    return Ov002_CanActivateOncePerTurn(a, b);
}
