#include "../game/ov002_effect_steps.h"
#include "../game/ov002_target_monster.h"

int Ov002_FitsSlotDestroyMonsterTarget(Ov002Effect *effect, int player, int targetSlot) {
    Ov002CardWord *slot;

    if (targetSlot >= 5) {
        return 0;
    }
    slot = (Ov002CardWord *)(((char *)&DUEL) + (player & 1) * (int)sizeof(Ov002Player) +
            targetSlot * (int)sizeof(Ov002Slot) +
            0x30);
    if (slot->id == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, targetSlot) != 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, targetSlot) == 0) {
        return 0;
    }
    return Ov002_CanEffectDestroySlot(effect, player, targetSlot, 1) != 0;
}
