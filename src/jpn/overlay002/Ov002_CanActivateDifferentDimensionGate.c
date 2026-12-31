#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"

/* Only as an off-field trigger: one of the two copies recorded in the value (each in the upper
 * 13 bits of a half) must be removed from play. */
int Ov002_CanActivateDifferentDimensionGate(Ov002Effect *effect) {
    u16 high, low;
    int location;

    if (effect->category != OFF_FIELD_TRIGGER) {
        return 0;
    }

    high = (u16)(effect->value >> 16);
    location = Ov002_FindCard(high >> 3);
    if ((((u16)location >> 8) & 0xff) == REMOVED) {
        return 1;
    }

    low = (u16)effect->value;
    location = Ov002_FindCard(low >> 3);
    return (((u16)location >> 8) & 0xff) == REMOVED;
}
