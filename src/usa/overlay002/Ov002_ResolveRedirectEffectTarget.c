#include "../game/ov002_effect_steps.h"
#include "../game/ov002_resolve.h"

int Ov002_ResolveRedirectEffectTarget(Ov002Effect *effect, Ov002Effect *previous) {
    int target;

    if (Ov002_IsTargetStillThere(effect, 0, &target) != 0) {
        int player = (u8)target;
        int slot = (u8)((u16)target >> 8);

        if (SLOT(player, slot).card.id != 0) {
            previous->targets[0] = effect->targets[0];
        }
    }
    return 0;
}
