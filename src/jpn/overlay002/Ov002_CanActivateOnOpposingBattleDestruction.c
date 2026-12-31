#include "../game/ov002_battle.h"

int Ov002_CanActivateOnOpposingBattleDestruction(Ov002Effect *effect) {
    if (effect->event == EVENT_DESTROYED) {
        if (effect->departure.controller == effect->player) {
            return 0;
        }
        return 2;
    }
    return 0;
}
