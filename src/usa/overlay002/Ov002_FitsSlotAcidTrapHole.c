#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"

extern char gOv002_Duel_BattlePosition[]; /* First slot's battle position. */

/* A face-down monster in Defense Position that the effect can target. */
int Ov002_FitsSlotAcidTrapHole(Ov002Effect *effect, int player, int slot) {
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (ACTIVE(PLAYER_OFFSET(player), slot) != 0) {
        return 0;
    }
    /* Keep the byte offsets for battlePosition to match the indexed loads. */
    if (*(u16 *)(gOv002_Duel_BattlePosition + PLAYER_OFFSET(player) + SLOT_OFFSET(slot)) == 0) {
        return 0;
    }
    return Ov002_CanTargetSlot(effect, player, slot) != 0;
}
