#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "ov002_core.h"

int Ov002_FitsSlotMysticBox(Ov002Effect *effect, int player, int idx) {
    Ov002Slot *row;
    if (idx >= 5) {
        return 0;
    }
    row = &gOv002_Duel.players[player & 1].slots[idx];
    if (row->card.id == 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, idx) == 0) {
        return 0;
    }
    if (player == effect->player) {
        if (Ov002_CanChangeControl(player, idx, effect->id) == 0) {
            return 0;
        }
    } else {
        if (Ov002_CanEffectDestroySlot(effect, player, idx, 1) == 0) {
            return 0;
        }
    }
    return 1;
}
