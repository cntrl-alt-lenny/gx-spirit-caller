#include "../game/ov002_battle.h"

int Ov002_CanActivateOnOpposingBattleLoss(Ov002Effect *effect) {
    if (effect->event == EVENT_DESTROYED) {
        return effect->departure.controller == 1 - effect->player;
    }
    return 0;
}
