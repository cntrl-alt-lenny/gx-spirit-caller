#include "../game/ov002_player_fields.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"

/* A face-down monster in Defense Position that the effect can target. */
int Ov002_FitsSlotAcidTrapHole(Ov002Effect *effect, int player, int slot) {
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (SLOT(player, slot).active != 0) {
        return 0;
    }
    if (SLOT(player, slot).battlePosition == 0) {
        return 0;
    }
    return Ov002_CanTargetSlot(effect, player, slot) != 0;
}
