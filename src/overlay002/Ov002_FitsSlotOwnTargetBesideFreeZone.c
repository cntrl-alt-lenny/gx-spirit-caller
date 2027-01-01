#include "ov002_core.h"
#include "game/ov002_effect.h"

/* A monster of the player that the effect can reach, with a free monster zone next to it. */
int Ov002_FitsSlotOwnTargetBesideFreeZone(Ov002Effect *effect, int player, int slot) {
    if (effect->player != player) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    if (slot < 4) {
        if (Ov002_IsZoneFreeIncludingBattle(player, slot + 1) != 0) {
            return 1;
        }
    }
    if (slot > 0) {
        if (Ov002_IsZoneFreeIncludingBattle(player, slot - 1) != 0) {
            return 1;
        }
    }
    return 0;
}
