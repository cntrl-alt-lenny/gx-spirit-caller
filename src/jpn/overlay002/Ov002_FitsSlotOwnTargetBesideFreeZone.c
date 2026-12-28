/* Ov002_FitsSlotOwnTargetBesideFreeZone: gate chain -- effect->player must equal player, idx must
 * be <5, Ov002_CanTargetSlot(effect,player,idx) must be nonzero, and
 * Ov002_IsSlotUnaffectedByEffect(effect,player,idx) must be ZERO. Then, if idx<4 and
 * Ov002_IsZoneFreeIncludingBattle(player,idx+1) is nonzero, return 1; else if idx>0
 * and Ov002_IsZoneFreeIncludingBattle(player,idx-1) is nonzero, return 1; else 0. */
#include "ov002_core.h"
#include "../game/ov002_effect.h"

extern int Ov002_IsZoneFreeIncludingBattle(int player, int slot);

int Ov002_FitsSlotOwnTargetBesideFreeZone(Ov002Effect *effect, int player, int idx) {
    if (effect->player != player) {
        return 0;
    }
    if (idx >= 5) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, idx) == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, idx) != 0) {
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
