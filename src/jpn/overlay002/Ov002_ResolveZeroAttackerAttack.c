#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

int Ov002_ResolveZeroAttackerAttack(Ov002Effect *effect) {
    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        int target = Ov002_GetTargetSlot(effect, 0);
        int player = target & 0xff;
        u16 location = (u16)target;
        int slot = (location >> 8) & 0xff;
        if (ACTIVE(PLAYER_OFFSET(player), slot) != 0) {
            Ov002_QueueAddSlotEffect(player, slot, EFFECT_KEY_ZERO_ATTACK, 4, 0);
        }
    }
    return 0;
}
