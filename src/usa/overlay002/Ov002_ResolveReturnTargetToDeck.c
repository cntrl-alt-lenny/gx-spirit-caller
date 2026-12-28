#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_ReturnSlotToDeck(Ov002Effect *effect, int player, int slot);

int Ov002_ResolveReturnTargetToDeck(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    if (Ov002_IsTargetStillThere(effect, 0, 0)) {
        int target = Ov002_GetTargetSlot(effect, 0);
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;

        if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
            Ov002_ReturnSlotToDeck(effect, player, slot);
        }
    }
    return 0;
}
