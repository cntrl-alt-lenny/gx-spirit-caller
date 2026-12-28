#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

int Ov002_CanActivateTargetAttacker(Ov002Effect *effect) {
    int player;
    int attacker;

    if (effect->event != EVENT_ATTACK) {
        return 0;
    }
    if (effect->value == 0) {
        return 0;
    }
    player = effect->player;
    attacker = BATTLE.player;
    if (attacker != (1 - player)) {
        return 0;
    }
    return Ov002_CanTargetSlot(effect, attacker, BATTLE.slot) != 0;
}
