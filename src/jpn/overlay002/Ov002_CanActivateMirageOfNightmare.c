#include "../game/ov002_duel.h"
#include "../game/ov002_slot_effects.h"

typedef struct {
    u16 a;
    u16 side : 1;
    u16 idx : 5;
    u16 rest : 10;
} Arg;

int Ov002_CanActivateMirageOfNightmare(Arg *p)
{
    if (gOv002_Duel.turnPlayer != p->side) {
        return gOv002_Duel.players[p->side & 1].handCount < 4;
    }
    return Ov002_SlotHasEffect(p->side, p->idx, p->a);
}
