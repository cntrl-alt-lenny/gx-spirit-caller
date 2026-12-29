#include "../game/ov002_duel.h"
/* Ov002_FitsSlotStraightFlush: guard chain (player!=effect->player, 5<=idx<10,
 * slot.id!=0) to a shared "return 0" tail; else forward to
 * Ov002_CanEffectDestroySlot as a boolean. */
#include "ov002_core.h"
#include "../game/ov002_effect.h"

int Ov002_FitsSlotStraightFlush(Ov002Effect *effect, int player, int idx) {
    if (player == effect->player) {
        return 0;
    }
    if (idx < 5) {
        return 0;
    }
    if (idx >= 10) {
        return 0;
    }
    {
        char *row = (char *)&gOv002_Duel + (player & 1) * 0x868;
        Ov002CardWord *slot = (Ov002CardWord *)(idx * 20 + row + 0x30);
        if (slot->id == 0) {
            return 0;
        }
    }
    return Ov002_CanEffectDestroySlot(effect, player, idx, 0) != 0;
}
