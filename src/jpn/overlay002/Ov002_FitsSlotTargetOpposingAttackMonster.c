#include "../game/ov002_effect_steps.h"
#include "../game/ov002_target_monster.h"

/* A targetable face-up Attack Position monster of the other player. */
int Ov002_FitsSlotTargetOpposingAttackMonster(Ov002Effect *effect, int player, int slot) {
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    if (SLOT(player, slot).battlePosition != 0) {
        return 0;
    }
    return Ov002_CanTargetSlot(effect, player, slot) != 0;
}
