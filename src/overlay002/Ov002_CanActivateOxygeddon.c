#include "game/ov002_areas.h"

/* Ov002_CanActivateOxygeddon: C-39 — helper(bit0@2, 0xb, f0@0, b6_14@4) != 0. */
typedef unsigned short u16;
struct S0220b774 { u16 f0; u16 bit0:1; u16 r2:15; u16 f4lo6:6; u16 b6_14:9; u16 f4b15:1; };
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
int Ov002_CanActivateOxygeddon(struct S0220b774 *self) {
    return Ov002_SlotHasEffectValue(self->bit0, PLAYER_EFFECTS, self->f0, self->b6_14) != 0;
}
