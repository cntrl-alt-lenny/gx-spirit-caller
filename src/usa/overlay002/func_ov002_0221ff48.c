#include "../game/ov002_effect_steps.h"
#include "../game/ov002_resolve.h"

int Ov002_ResolveApplySelfSlotEffect(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    u16 side = effect->player;
    u16 idx = effect->slot;
    u16 copy = effect->copy;

    if (COPY(SLOT(side, idx).card) != copy) {
        return 0;
    }
    if (SLOT(side, idx).faceUp != 0) {
        int amount = 0;
        if (effect->id == 0x1835) {
            amount = effect->targets[2] * 1000;
        }
        Ov002_QueueAddSlotEffect(side, idx, effect->id, 3, (u16)amount);
    }
    return 0;
}
