#include "../game/ov002_effect_steps.h"

enum { OWN_TARGETS = 5, EXTRA_TARGETS = 128 };

/* A target on the field. The copy number is above these bits. */
typedef struct {
    u16 player : 1;
    u16 slot : 4;
    u16 : 11;
} TargetPlace;

/* EFFECTS.extraTargets, a ring shared by all effects. */
extern u16 gOv002_ExtraTargets[];

/* The place of a target: the player in the low byte, the slot in the high byte. The first five
 * targets are in the effect, the others in the ring. */
u16 Ov002_GetTargetSlot(Ov002Effect *effect, int index) {
    TargetPlace *place;

    if (index < OWN_TARGETS) {
        place = (TargetPlace *)&effect->targets[index];
    } else {
        int extraIndex = (effect->targetBase + index - OWN_TARGETS) % EXTRA_TARGETS;

        place = (TargetPlace *)&gOv002_ExtraTargets[extraIndex];
    }
    return (u8)place->player | ((u8)place->slot << 8);
}
