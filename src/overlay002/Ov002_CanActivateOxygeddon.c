#include "game/ov002_effect.h"
#include "game/ov002_areas.h"

/* Ov002_CanActivateOxygeddon: C-39 — helper(bit0@2, 0xb, f0@0, b6_14@4) != 0. */
typedef unsigned short u16;
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
int Ov002_CanActivateOxygeddon(Ov002Effect *self) {
    return Ov002_SlotHasEffectValue(self->player, PLAYER_EFFECTS, self->id, self->copy) != 0;
}
