#include "../game/ov002_chain_state.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_resolve_moves.h"

int Ov002_ResolveDeal1000PerSlotThenDestroy(Ov002Effect *self, Ov002Effect *previous) {
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        Ov002_DealEffectDamage(self, 1 - self->player, Ov002_CountFittingSlots(self) * 1000);
        return 0x7f;
    case 0x7f:
        return Ov002_ResolveDestroyFittingSlots(self, previous);
    }
    return 0;
}
