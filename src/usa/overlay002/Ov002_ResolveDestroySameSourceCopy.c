#include "../game/ov002_effect_steps.h"
#include "../game/ov002_leave_field.h"

/* Destroys the source slot if it still holds the source copy. */
int Ov002_ResolveDestroySameSourceCopy(Ov002Effect *effect) {
    if (effect->copy != COPY(SLOT(effect->player, effect->slot).card)) {
        return 0;
    }
    Ov002_DestroySlotBySourceId(effect->player, effect->slot, 0, 0);
    return 0;
}
