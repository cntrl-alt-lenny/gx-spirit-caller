#include "../game/ov002_effect_steps.h"
#include "../game/ov002_target_monster.h"

int Ov002_FitsSlotDestroyAllMonsters(Ov002Effect *effect, int player, int slot) {
    Ov002Slot *sr;

    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    sr = &SLOT(player, slot);
    if (sr->card.id == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    return Ov002_CanEffectDestroySlot(effect, player, slot, 0) != 0;
}
