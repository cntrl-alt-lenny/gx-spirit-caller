#include "../game/ov002_effect_steps.h"
#include "../game/ov002_choose_targets.h"
#include "../game/ov002_request.h"

/* Tosses three coins and destroys the target if the reply is 2 or more. */
int Ov002_ResolveDestroyOnTwoOfThreeHeads(Ov002Effect *effect) {
    int state;

    if (effect->effectNegated != 0) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        state = EFFECTS.resolveResult;
        switch (state) {
        case RESOLVE_BEGIN:
            Ov002_RequestCoinToss(effect->player, effect->slot, 3, 1);
            return 0x7f;
        case 0x7f:
            if (DUEL.replyValues[1] >= 2) {
                Ov002_TryDestroyFirstTarget(effect);
            }
            return 0;
        }
    }
    return 0;
}
