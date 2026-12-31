#include "../game/ov002_effect.h"
#include "../game/ov002_slot_stats.h"

/* Ov002_FitsSlotSpiritualism: slot wrapper — opponent guard; for in-range idx also
 * require Ov002_IsTrapMonster; then card.id guard and Ov002_CanTargetSlot. */
#include "../game/ov002_duel.h"

int Ov002_FitsSlotSpiritualism(Ov002Effect *self, int player, int idx) {
    Ov002Slot *sr;
    if (player == self->player) {
        return 0;
    }
    if (idx < 5) {
        if (Ov002_IsTrapMonster(player, idx) == 0) {
            return 0;
        }
    }
    sr = &gOv002_Duel.players[player & 1].slots[idx];
    if (sr->card.id == 0) {
        return 0;
    }
    return Ov002_CanTargetSlot(self, player, idx) != 0;
}
