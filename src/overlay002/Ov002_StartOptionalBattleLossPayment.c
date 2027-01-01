#include "game/ov002_effect_steps.h"
#include "game/ov002_battle.h"
#include "game/ov002_start_effect.h"

int Ov002_StartOptionalBattleLossPayment(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->event != EVENT_DESTROYED) {
        return 1;
    }
    return Ov002_StartOptionalLifePointCost(effect, previous);
}
