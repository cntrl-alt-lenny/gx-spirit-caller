/* Ov002_FitsSlotOwnTargetBesideFreeZone: gate chain -- self->b0 must equal player, idx must
 * be <5, func_ov002_021c1ef0(self,player,idx) must be nonzero, and
 * func_ov002_021c1e44(self,player,idx) must be ZERO. Then, if idx<4 and
 * Ov002_IsZoneFreeIncludingBattle(player,idx+1) is nonzero, return 1; else if idx>0
 * and Ov002_IsZoneFreeIncludingBattle(player,idx-1) is nonzero, return 1; else 0. */
#include "ov002_core.h"

extern int Ov002_IsZoneFreeIncludingBattle(int side, int idx);

int Ov002_FitsSlotOwnTargetBesideFreeZone(struct Ov002Self *self, int player, int idx) {
    if (self->b0 != player) {
        return 0;
    }
    if (idx >= 5) {
        return 0;
    }
    if (func_ov002_021c1ef0(self, player, idx) == 0) {
        return 0;
    }
    if (func_ov002_021c1e44(self, player, idx) != 0) {
        return 0;
    }
    if (idx < 4) {
        if (Ov002_IsZoneFreeIncludingBattle(player, idx + 1) != 0) {
            return 1;
        }
    }
    if (idx > 0) {
        if (Ov002_IsZoneFreeIncludingBattle(player, idx - 1) != 0) {
            return 1;
        }
    }
    return 0;
}
