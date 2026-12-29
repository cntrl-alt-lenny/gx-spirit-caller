#include "../game/ov002_effect.h"
#include "../game/ov002_target_monster.h"
#include "../game/ov002_target_slot.h"

#include "ov002_core.h"

int Ov002_FitsSlotBubbleShuffle(Ov002Effect *self, int player, int slot) {
    if (player == self->player) {
        return Ov002_FitsSlotOwnFaceUpTargetByTypeOrId(self, player, slot);
    }
    return Ov002_FitsSlotTargetOpposingAttackMonster(self, player, slot);
}
