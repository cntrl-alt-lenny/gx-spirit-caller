#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateOnOpposingAttack(Ov002Effect *effect, Ov002Effect *unusedContext) {
    int event = effect->event;

    if (event != EVENT_ATTACK) {
        return 0;
    }
    if ((int)effect->value == 0) {
        return 0;
    }
    return BATTLE.player != effect->player;
}
