#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"

/* In phase 0x80 an existing 0x14c4 effect stops recovery. */
#include "ov002_core.h"
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern int Ov002_ResolveRecoverSelfFromGrave(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_ResolveMagicalBlast(Ov002Effect *self, Ov002Effect *arg1) {
    if (CE288->f_5a8 == 0x80) {
        if (Ov002_SlotHasEffect(self->player, PLAYER_EFFECTS, 0x14c4) != 0) {
            return 0;
        }
        Ov002_AddPlayerEffect(self->player, 0x14c4, 1, 0);
    }
    return Ov002_ResolveRecoverSelfFromGrave(self, arg1);
}
