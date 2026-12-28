#include "../game/ov002_effect.h"

/* Ov002_FitsSlotBubbleShuffle: dispatch on whether arg1 matches the self.player flag
 * (arg1/arg2 passed through to both targets). */
#include "ov002_core.h"
extern int Ov002_FitsSlotOwnFaceUpTargetByTypeOrId(Ov002Effect *effect, int player, int slot);
extern int Ov002_FitsSlotTargetOpposingAttackMonster(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotBubbleShuffle(Ov002Effect *self, int arg1, int arg2) {
    if (arg1 == self->player) return Ov002_FitsSlotOwnFaceUpTargetByTypeOrId(self, arg1, arg2);
    return Ov002_FitsSlotTargetOpposingAttackMonster(self, arg1, arg2);
}
