#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind);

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
