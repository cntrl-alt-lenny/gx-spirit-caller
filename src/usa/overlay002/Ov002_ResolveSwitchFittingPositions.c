#include "../game/ov002_effect_steps.h"
#include "../game/ov002_resolve.h"
#include "../game/ov002_summon.h"

int Ov002_ResolveSwitchFittingPositions(Ov002Effect *effect) {
    int side;

    for (int j, i = 0; i < 2; i++) {
        side = DUEL.turnPlayer ^ i;
        for (j = 0; j < 5; j++) {
            if (Ov002_EffectStillFitsSlot(effect, side, j)) {
                Ov002_TryChangePosition(effect, side, j, 0, 0);
            }
        }
    }
    return 0;
}
