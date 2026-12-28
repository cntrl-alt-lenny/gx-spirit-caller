#include "../game/ov002_effect_steps.h"

extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);

/* Takes a tenth of the card's counter. If that is 0x18c3, adds a slot effect of the
 * card's own id; otherwise it becomes the new counter. */
int Ov002_ResolveDivideCounterOrMarkSelf(Ov002Effect *effect) {
    int value;

    if (effect->copy != COPY(SLOT(effect->player, effect->slot).card)) {
        return 0;
    }
    if (SLOT(effect->player, effect->slot).faceUp == 0) {
        return 0;
    }
    value = SLOT(effect->player, effect->slot).counter / 10;
    switch (value) {
    case 0x18c3:
        Ov002_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 3, 0);
        break;
    default:
        Ov002_QueueSetSlotCounter(effect->player, effect->slot, value);
    }
    return 0;
}
