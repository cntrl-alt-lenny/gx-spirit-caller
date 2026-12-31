#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_slot_stats.h"

int Ov002_FitsSlotDestroyOtherFaceUpLowAtk(Ov002Effect *effect, int player, int idx) {
    if (idx > 4) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].card.id == 0) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].active == 0) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].card.index * 2 + gOv002_Duel.players[player & 1].slots[idx].card.player == effect->copy) {
        return 0;
    }
    if (Ov002_CanEffectDestroySlot(effect, player, idx, 1) == 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, idx) == 0) {
        return 0;
    }
    return Ov002_GetSlotAttack(player, idx) <= 1000;
}
