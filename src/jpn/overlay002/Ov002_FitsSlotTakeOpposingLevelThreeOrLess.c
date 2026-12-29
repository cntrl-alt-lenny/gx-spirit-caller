#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_slot_stats.h"

int Ov002_FitsSlotTakeOpposingLevelThreeOrLess(Ov002Effect *effect, int player, int idx) {
    Ov002CardWord *slot;

    if (idx >= 5) {
        return 0;
    }

    slot = &gOv002_Duel.players[player & 1].slots[idx].card;
    if (slot->id == 0) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].active == 0) {
        return 0;
    }
    if (Ov002_CanChangeControl(player, idx, effect->id) == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, idx) != 0) {
        return 0;
    }
    return Ov002_GetSlotLevel(player, idx) <= 3;
}
