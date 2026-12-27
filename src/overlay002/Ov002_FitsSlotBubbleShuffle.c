/* Ov002_FitsSlotBubbleShuffle: dispatch on whether arg1 matches the self.player flag
 * (arg1/arg2 passed through to both targets). */
#include "ov002_core.h"
extern int Ov002_FitsSlotOwnFaceUpTargetByTypeOrId(struct Ov002Self *effect, int player, int slot);
extern int Ov002_FitsSlotTargetOpposingAttackMonster(struct Ov002Self *self, int player, int slot);
int Ov002_FitsSlotBubbleShuffle(struct Ov002Self *self, int arg1, int arg2) {
    if (arg1 == self->b0) return Ov002_FitsSlotOwnFaceUpTargetByTypeOrId(self, arg1, arg2);
    return Ov002_FitsSlotTargetOpposingAttackMonster(self, arg1, arg2);
}
