#include "../game/ov002_effect_steps.h"

extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);

/* Destroys the source slot if it still holds the source copy. */
int Ov002_ResolveDestroySameSourceCopy(Ov002Effect *effect) {
    if (effect->copy != COPY(SLOT(effect->player, effect->slot).card)) {
        return 0;
    }
    Ov002_DestroySlotByCardId(effect->player, effect->slot, 0, 0);
    return 0;
}
