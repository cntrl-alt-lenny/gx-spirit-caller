#include "../game/ov002_effect_steps.h"

int func_ov002_0221ff48(Ov002Effect *effect, int unusedPrevious) {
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
