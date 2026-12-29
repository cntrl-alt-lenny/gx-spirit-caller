#include "../game/ov002_effect_steps.h"
#include "../game/ov002_resolve.h"

int Ov002_ResolveApplyEffectToSelf(Ov002Effect *effect) {
    u16 index = effect->copy;
    u16 side = effect->player;
    u16 pos = effect->slot;
    int extra = 0;

    if (index != COPY(SLOT(side, pos).card)) {
        return 0;
    }
    if (SLOT(side, pos).faceUp == 0) {
        return 0;
    }
    if (effect->id == RAVIEL_LORD_OF_PHANTASMS) {
        extra = effect->targets[0];
    }
    Ov002_QueueAddSlotEffect(side, pos, effect->id, 2, extra);
    return 0;
}
