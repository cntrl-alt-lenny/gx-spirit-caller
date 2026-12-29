#include "../game/ov002_duel.h"

#include "../game/ov002_effect.h"

int Ov002_CanActivateWithNormalOrFlipSummonMark(Ov002Effect *effect) {
    int player = effect->player & 1;
    int slot = effect->slot;
    unsigned flags = gOv002_Duel.players[player].slots[slot].flags;
    if (((flags >> 16) & 1) || ((flags >> 17) & 1)) {
        return 1;
    }
    return 0;
}
