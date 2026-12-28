#include "game/ov002_core.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"

extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *stats);

/* An opposing monster in the current battle that can be targeted, is not immune to the effect
 * and has at least 100 ATK or DEF. */
int Ov002_FitsSlotBarkOfDarkRuler(Ov002Effect *effect, int player, int slot) {
    Ov002CardStats stats;
    int highest;

    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (!((BATTLE.player == player && BATTLE.slot == slot) ||
                (BATTLE.other == player && BATTLE.otherSlot == slot))) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    Ov002_ComputeCardStats(player, slot, &stats);
    highest = stats.attack > stats.defense ? stats.attack : stats.defense;
    if (highest / 100 == 0) {
        return 0;
    }
    return 1;
}
