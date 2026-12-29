#include "../game/ov002_effect_steps.h"
#include "../game/ov002_choose_targets.h"

/* The first two targets must be different opposing cards, the third an own card.
 * Ov002_StoreFieldTargetCopy counts the stored targets in choiceCount. */
int Ov002_FitsTwoOpposingThenOwn(Ov002Effect *effect, int player, int slot) {
    int storedTargets;

    if (Ov002_EffectFitsSlot(effect, player, slot) == 0) {
        return 0;
    }
    storedTargets = effect->choiceCount;
    switch (storedTargets) {
    case 2:
        return player == effect->player;
    case 1: {
        u16 location = (u8)player | ((u16)(u8)slot << 8);

        if (Ov002_GetTargetSlot(effect, 0) == location) {
            return 0;
        }
    }
        /* fallthrough */
    case 0:
        if (effect->player != player) {
            return 1;
        }
        break;
    }
    return 0;
}
