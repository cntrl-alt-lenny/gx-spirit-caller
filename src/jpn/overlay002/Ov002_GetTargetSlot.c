#include "../game/ov002_effect.h"
#include "../game/ov002_effect_steps.h"

enum { OWN_TARGETS = 5, EXTRA_TARGETS = 128 };

/* The place of a target: the player in the low byte, the slot in the high byte. The first five
 * targets are in the effect, the others in the ring. */
u16 Ov002_GetTargetSlot(Ov002Effect *effect, int index) {
    Ov002PackedTarget *place;

    if (index < OWN_TARGETS) {
        place = &effect->packedTargets[index];
    } else {
        int extraIndex = (effect->targetBase + index - OWN_TARGETS) % EXTRA_TARGETS;

        place = &gOv002_ExtraTargets.packed[extraIndex];
    }
    return (u8)place->player | ((u8)place->slot << 8);
}
