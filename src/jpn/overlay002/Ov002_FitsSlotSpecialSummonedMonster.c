#include "../game/ov002_effect_steps.h"
#include "../game/ov002_target_monster.h"

/* Slot flag 4 marks a Special Summoned monster. */
int Ov002_FitsSlotSpecialSummonedMonster(Ov002Effect *effect, int player, int slot) {
    u32 id = SLOT(player, slot).card.id;

    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    return (SLOT(player, slot).flags >> 4) & 1;
}
