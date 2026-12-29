#include "../game/ov002_effect_steps.h"
#include "../game/ov002_resolve.h"

int Ov002_ResolveApplySelfBattleEffect(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int side = effect->player;
    int idx = effect->slot;
    Ov002CardWord *slot = &SLOT(side, idx).card;

    if (effect->copy != COPY_AT(slot)) {
        return 0;
    }
    if (SLOT(side, idx).faceUp != 0) {
        Ov002_QueueAddSlotEffect(side, idx, effect->id, 4, 1);
    }
    return 0;
}
