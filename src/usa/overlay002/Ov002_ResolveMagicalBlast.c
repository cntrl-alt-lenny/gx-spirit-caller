#include "../game/ov002_effect_steps.h"
#include "../game/ov002_resolve_moves.h"

/* Check and set the recovery marker only on the first step. */
int Ov002_ResolveMagicalBlast(Ov002Effect *effect, Ov002Effect *previous) {
    if (EFFECTS.resolveResult == RESOLVE_BEGIN) {
        if (Ov002_SlotHasEffect(effect->player, PLAYER_EFFECTS, 0x14c4) != 0) {
            return 0;
        }
        Ov002_QueueAddPlayerEffect(effect->player, 0x14c4, 1, 0);
    }
    return Ov002_ResolveRecoverSelfFromGrave(effect, previous);
}
