#include "../game/ov002_field.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_target_monster.h"

int Ov002_FitsSlotFaceUpMonsterByStoredAttack(Ov002Effect *effect, int player, int targetSlot) {
    if (targetSlot >= MONSTER_SLOTS) {
        return 0;
    }
    if (SLOT(player, targetSlot).card.id == 0) {
        return 0;
    }
    if (SLOT(player, targetSlot).faceUp == 0) {
        return 0;
    }
    if (effect->statStored != 0) {
        return effect->targets[0] == Ov002_GetSlotAttack(player, targetSlot);
    }
    return 1;
}
