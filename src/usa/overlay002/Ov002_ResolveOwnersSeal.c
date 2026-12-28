#include "../game/ov002_effect_steps.h"

extern int Ov002_GetFittingSlots(void *effect);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter,
        u16 value);
extern void Ov002_RequestChangeControl(int player, int slot);

/* Changes the control of each fitting monster, one request at a time. Here targetIndex holds the
 * mask of the slots and dieAttempt the next slot to look at. */
int Ov002_ResolveOwnersSeal(Ov002Effect *effect) {
    int side, slot;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        EFFECTS.targetIndex = Ov002_GetFittingSlots(effect);
        if (EFFECTS.targetIndex == 0) {
            return 0;
        }
        Ov002_BeginEventGroup();
        EFFECTS.dieAttempt = 0;
        return 0x7f;
    case 0x7f:
        for (; EFFECTS.dieAttempt < 2 * MONSTER_SLOTS; EFFECTS.dieAttempt++) {
            side = effect->player ^ EFFECTS.dieAttempt / MONSTER_SLOTS;
            slot = EFFECTS.dieAttempt % MONSTER_SLOTS;
            if (EFFECTS.targetIndex & (1 << (slot + (side << 4)))) {
                Ov002_TryAddSlotEffect(effect, side, slot, effect->id, 5, 0);
                Ov002_RequestChangeControl(side, slot);
                EFFECTS.dieAttempt++;
                return 0x7f;
            }
        }
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
