#include "../game/ov002_field.h"
#include "../game/ov002_slot_stats.h"

int Ov002_FitsSlotDestroyOpposingSetSpellTrap(Ov002Effect *effect, int player, int targetSlot) {
    if (SLOT(player, targetSlot).card.id == 0) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (targetSlot < MONSTER_SLOTS) {
        if (Ov002_IsTrapMonster(player, targetSlot) == 0) {
            return 0;
        }
    }
    if (SLOT(player, targetSlot).faceUp != 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, targetSlot) == 0) {
        return 0;
    }
    return Ov002_CanEffectDestroySlot(effect, player, targetSlot, 1) != 0;
}
