#include "../game/ov002_chain.h"

extern int Ov002_CountCopyEffects(int copy, int effectId);
extern int Ov002_ChooseFieldTarget(Ov002Effect *effect, Ov002Effect *previous);

/* Nothing to choose until the source copy holds three nodes of its own effect. */
int Ov002_ChooseFieldTargetAfterThreeEffects(Ov002Effect *effect, Ov002Effect *previous) {
    int count = Ov002_CountCopyEffects(effect->copy, effect->id);
    if (count < 3) {
        return 1;
    }
    return Ov002_ChooseFieldTarget(effect, previous);
}
