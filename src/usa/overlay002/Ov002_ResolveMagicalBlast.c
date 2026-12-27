#include "game/ov002_areas.h"

/* Step 0x80 adds effect 0x14c4 before recovery or stops if the effect is already present. */
#include "ov002_core.h"
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern int Ov002_ResolveRecoverSelfFromGrave(void *effect, int arg1);

int Ov002_ResolveMagicalBlast(struct Ov002Self *self, int arg1) {
    if (CE288->f_5a8 == 0x80) {
        if (Ov002_SlotHasEffect(self->b0, PLAYER_EFFECTS, 0x14c4) != 0) {
            return 0;
        }
        Ov002_AddPlayerEffect(self->b0, 0x14c4, 1, 0);
    }
    return Ov002_ResolveRecoverSelfFromGrave(self, arg1);
}
