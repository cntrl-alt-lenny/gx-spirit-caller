#include "../game/ov002_ai.h"

extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, int player);

int Ov002_AiHasFlipTargetAfterPlacement(Ov002Effect *effect) {
    int targets;
    u32 player = effect->player & 1;
    u32 slot = effect->slot;

    if (DUEL.players[player].slots[slot].flags >> 21 & 1) {
        return 0;
    }
    effect->category = 1;
    targets = Ov002_CountFittingSlotsOf(effect, 1 - effect->player);
    effect->category = 3;
    return targets != 0;
}
