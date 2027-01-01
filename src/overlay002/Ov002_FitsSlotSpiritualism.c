#include "game/ov002_effect.h"
#include "game/ov002_slot_stats.h"
#include "game/ov002_duel.h"

/* An opposing back-row card, or a Trap Monster in a monster zone, that the effect may target. */
int Ov002_FitsSlotSpiritualism(Ov002Effect *effect, int player, int slot) {
    Ov002Slot *target;
    if (player == effect->player) {
        return 0;
    }
    if (slot < 5) {
        if (Ov002_IsTrapMonster(player, slot) == 0) {
            return 0;
        }
    }
    target = &gOv002_Duel.players[player & 1].slots[slot];
    if (target->card.id == 0) {
        return 0;
    }
    return Ov002_CanTargetSlot(effect, player, slot) != 0;
}
