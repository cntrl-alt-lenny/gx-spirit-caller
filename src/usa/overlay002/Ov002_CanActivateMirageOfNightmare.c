#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_slot_effects.h"

int Ov002_CanActivateMirageOfNightmare(Ov002Effect *p)
{
    if (gOv002_Duel.turnPlayer != p->player) {
        return gOv002_Duel.players[p->player & 1].handCount < 4;
    }
    return Ov002_SlotHasEffect(p->player, p->slot, p->id);
}
