#include "../game/ov002_effect.h"

struct G { char pad[0x5a8]; int mode; };
extern struct G gOv002_Chain;
extern int Ov002_CountFittingSlots(Ov002Effect *effect);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);
extern int Ov002_ResolveDestroyFittingSlots(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveDeal1000PerSlotThenDestroy(Ov002Effect *self, Ov002Effect *previous) {
    switch (gOv002_Chain.mode) {
    case 0x80:
        Ov002_DealEffectDamage(self, 1 - self->player, Ov002_CountFittingSlots(self) * 1000);
        return 0x7f;
    case 0x7f:
        return Ov002_ResolveDestroyFittingSlots(self, previous);
    }
    return 0;
}
