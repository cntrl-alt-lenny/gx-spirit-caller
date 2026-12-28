#include "../game/ov002_effect_steps.h"

extern int Ov002_CountMonsters(int player);
extern int Ov002_ResolveSpecialSummonFromHand(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_ResolveCallOfTheMummy(Ov002Effect *effect, Ov002Effect *previous) {
    if (EFFECTS.resolveResult == RESOLVE_BEGIN) {
        if (Ov002_CountMonsters(effect->player) != 0) {
            return 0;
        }
    }
    return Ov002_ResolveSpecialSummonFromHand(effect, previous);
}
