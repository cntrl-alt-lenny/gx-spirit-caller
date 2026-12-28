#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);

/* 2: a counter can be moved now. 3: only the card itself can be played. Ov002_CanActivateEffect
 * accepts both without looking for a target. */
int Ov002_CanActivatePitchBlackPowerStone(Ov002Effect *effect, Ov002Effect *context) {
    if (TURN.turnPlayer == effect->player) {
        if (Ov002_CanActivateOncePerTurn(effect, context) != 0) {
            if (Ov002_CountFittingSlots(effect) != 0) {
                return 2;
            }
        }
    }
    if (effect->category == 0) {
        return 3;
    }
    return 0;
}
