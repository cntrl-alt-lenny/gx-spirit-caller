#include "../game/ov002_effect.h"

#include "ov002_core.h"
extern int Ov002_FitsSlotOwnFaceUpTargetByTypeOrId(Ov002Effect *effect, int player, int slot);
extern int Ov002_FitsSlotTargetOpposingAttackMonster(Ov002Effect *effect, int player, int slot);

int Ov002_FitsSlotBubbleShuffle(Ov002Effect *self, int player, int slot) {
    if (player == self->player) {
        return Ov002_FitsSlotOwnFaceUpTargetByTypeOrId(self, player, slot);
    }
    return Ov002_FitsSlotTargetOpposingAttackMonster(self, player, slot);
}
