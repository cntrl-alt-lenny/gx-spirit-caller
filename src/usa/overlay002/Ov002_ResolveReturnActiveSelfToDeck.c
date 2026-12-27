#include "../game/ov002_effect_steps.h"

extern int Ov002_ReturnSlotToDeck(int, int, int);

int Ov002_ResolveReturnActiveSelfToDeck(Ov002Effect *effect) {
    int side = effect->player;
    int slot = effect->slot;
    Ov002CardWord *entry = &SLOT(side, slot).card;

    if (effect->copy != (COPY_AT(entry))) {
        return 0;
    }
    if (SLOT(side, slot).faceUp == 0) {
        return 0;
    }
    Ov002_ReturnSlotToDeck((int)effect, side, slot);
    return 0;
}
