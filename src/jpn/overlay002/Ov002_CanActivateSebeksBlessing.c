#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

/* The player's own direct attack must have dealt damage, and the attacker must be a valid target. */
int Ov002_CanActivateSebeksBlessing(Ov002Effect *effect) {
    int attackingPlayer;

    if (effect->event != EVENT_DAMAGE) {
        return 0;
    }
    attackingPlayer = BATTLE.player;
    if (attackingPlayer != effect->player) {
        return 0;
    }
    if (BATTLE.direct == 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, attackingPlayer, BATTLE.slot) == 0) {
        return 0;
    }
    return (u16)effect->value != 0; /* The low half of the event value is the damage. */
}
