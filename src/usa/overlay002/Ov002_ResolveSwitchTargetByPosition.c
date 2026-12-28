#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind);

/* A face-down monster in defence position is also turned face up; others only change position. */
int Ov002_ResolveSwitchTargetByPosition(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        int target = Ov002_GetTargetSlot(effect, 0);
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;

        if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
            if (SLOT(player, slot).faceUp == 0 && SLOT(player, slot).battlePosition != 0) {
                Ov002_TryChangePosition(effect, player, slot, 1, 2);
            } else {
                Ov002_TryChangePosition(effect, player, slot, 0, 0);
            }
        }
    }
    return 0;
}
