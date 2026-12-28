#include "game/ov002_areas.h"

/* Ov002_ResolveMagicalBlast: when CE288.f_5a8==0x80, gate on
 * Ov002_SlotHasEffect(self->b0,0xb,0x14c4)==0 then ping
 * Ov002_AddPlayerEffect(self->b0,0x14c4,1,0); always tail-calls
 * Ov002_ResolveRecoverSelfFromGrave(self,arg1). */
#include "ov002_core.h"
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
struct Ov002Effect;
extern int Ov002_ResolveRecoverSelfFromGrave(void *effect, void *arg1);

int Ov002_ResolveMagicalBlast(struct Ov002Self *self, struct Ov002Effect *arg1) {
    if (CE288->f_5a8 == 0x80) {
        if (Ov002_SlotHasEffect(self->b0, PLAYER_EFFECTS, 0x14c4) != 0) {
            return 0;
        }
        Ov002_AddPlayerEffect(self->b0, 0x14c4, 1, 0);
    }
    return Ov002_ResolveRecoverSelfFromGrave(self, arg1);
}
