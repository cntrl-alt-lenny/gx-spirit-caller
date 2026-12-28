#include "../game/ov002_effect_steps.h"

extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Ov002_ResolveRecoverSelfFromGrave(Ov002Effect *effect, Ov002Effect *unusedPrevious);

/* Check and set the recovery marker only on the first step. */
int Ov002_ResolveMagicalBlast(Ov002Effect *effect, Ov002Effect *previous) {
    if (EFFECTS.resolveResult == RESOLVE_BEGIN) {
        if (Ov002_SlotHasEffect(effect->player, PLAYER_EFFECTS, 0x14c4) != 0) {
            return 0;
        }
        Ov002_AddPlayerEffect(effect->player, 0x14c4, 1, 0);
    }
    return Ov002_ResolveRecoverSelfFromGrave(effect, previous);
}
