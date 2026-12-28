#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

/* Only while the opponent's monster attacks, and only if the effect can target and affect it. */
int Ov002_CanActivateDarkSpiritOfTheSilent(Ov002Effect *effect) {
    if (effect->event != EVENT_ATTACK && effect->event != EVENT_REPLY) {
        return 0;
    }
    if (BATTLE.player != 1 - effect->player) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, BATTLE.player, BATTLE.slot) == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, BATTLE.player, BATTLE.slot) == 0) {
        return 1;
    }
    return 0;
}
