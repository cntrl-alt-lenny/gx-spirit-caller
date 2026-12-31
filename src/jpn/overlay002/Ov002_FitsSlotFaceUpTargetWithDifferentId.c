#include "../game/ov002_duel.h"
#include "ov002_core.h"
#include "../game/ov002_effect.h"

int Ov002_FitsSlotFaceUpTargetWithDifferentId(Ov002Effect *effect, int player, int idx) {
    if (idx >= 5) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].card.id == 0) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].faceUp == 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, idx) == 0) {
        return 0;
    }
    return effect->id != Ov002_GetSlotCardId(player, idx);
}
