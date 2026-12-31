#include "../game/ov002_player_fields.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_target_monster.h"

/* An opposing monster in Attack Position. */
int Ov002_FitsSlotOpposingAttackPosition(Ov002Effect *effect, int player, int slot) {
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    return SLOT(player, slot).battlePosition == 0;
}
