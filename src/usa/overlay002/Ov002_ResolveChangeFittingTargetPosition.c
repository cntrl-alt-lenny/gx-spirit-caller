#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind);

int Ov002_ResolveChangeFittingTargetPosition(Ov002Effect *effect) {
    if (Ov002_IsTargetStillThere(effect, 0, 0) == 0) {
        goto ret0;
    }
    {
        int location = Ov002_GetTargetSlot(effect, 0);
        int player = location & 0xff;
        int slot = ((int)(u16)location >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot) == 0) {
            goto ret0;
        }
        if (effect->id == 0x1485) {
            Ov002_QueueSetSlotFlag(player, slot, 0x15, 1);
        }
        Ov002_TryChangePosition(effect, player, slot, 0, 0);
    }
ret0:
    return 0;
}
