#include "../game/ov002_effect_steps.h"
#include "../game/ov002_target_slot.h"

/* The equip test must return one here. Resolution accepts any nonzero result. */
int Ov002_FitsSlotEquipTarget(Ov002Effect *effect, int player, int slot) {
    if (Ov002_MeetsEquipRules(effect, player, slot) != 1) {
        return 0;
    }
    return Ov002_CanTargetSlot(effect, player, slot) != 0;
}
