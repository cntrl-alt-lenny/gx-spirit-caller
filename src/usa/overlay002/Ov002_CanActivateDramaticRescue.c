#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateSummonFromHandList(Ov002Effect *effect, Ov002Effect *context);
extern int Card_IsAmazoness(int id);

int Ov002_CanActivateDramaticRescue(Ov002Effect *effect, Ov002Effect *previous) {
    int i;

    if (!previous) {
        return 0;
    }
    gOv002_ExtraTargets.raw[EFFECTS.nextExtraTarget & 127] = 0;
    if (!Ov002_CanActivateSummonFromHandList(effect, previous)) {
        return 0;
    }
    for (i = 0; i < previous->targetCount; i++) {
        int target = Ov002_GetTargetSlot(previous, i);
        u32 slot = (u8)((u16)target >> 8);

        if (slot <= LAST_MONSTER_SLOT) {
            int player = (u8)target;

            if (SLOT(player, slot).active) {
                if (Card_IsAmazoness(Ov002_GetSlotCardId(player, slot))) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
