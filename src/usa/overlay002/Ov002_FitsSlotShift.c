#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_attack.h"

/* Another monster of the player that the attacker could attack in place of the present target. */
int Ov002_FitsSlotShift(Ov002Effect *effect, int player, int slot) {
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (effect->player != player) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    if (BATTLE.other == player && BATTLE.otherSlot == slot) {
        return 0;
    }
    return Ov002_CanAttackMonster(BATTLE.player, BATTLE.slot, player, slot, 0);
}
