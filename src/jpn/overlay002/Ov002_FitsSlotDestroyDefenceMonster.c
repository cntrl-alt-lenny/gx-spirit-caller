#include "../game/ov002_effect_steps.h"
#include "../game/ov002_target_monster.h"

/* A monster in defence position that the effect may target, destroy and affect. */
int Ov002_FitsSlotDestroyDefenceMonster(Ov002Effect *effect, int player, int targetSlot) {
    if (targetSlot > LAST_MONSTER_SLOT) {
        return 0;
    }
    if (SLOT(player, targetSlot).card.id == 0) {
        return 0;
    }
    if (SLOT(player, targetSlot).battlePosition == 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, targetSlot) == 0) {
        return 0;
    }
    if (Ov002_CanEffectDestroySlot(effect, player, targetSlot, 1) == 0) {
        return 0;
    }
    return Ov002_IsSlotUnaffectedByEffect(effect, player, targetSlot) == 0;
}
