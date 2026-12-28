#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int idx, int arg3, int arg4);

int Ov002_ResolveChangeFittingTargetPosition(Ov002Effect *effect) {
    if (Ov002_IsTargetStillThere(effect, 0, 0) == 0) {
        goto ret0;
    }
    {
        int result = Ov002_GetTargetSlot(effect, 0);
        int flag = result & 0xff;
        int field = ((int)(u16)result >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, flag, field) == 0) {
            goto ret0;
        }
        if (effect->id == 0x1485) {
            Ov002_QueueSetSlotFlag(flag, field, 0x15, 1);
        }
        Ov002_TryChangePosition(effect, flag, field, 0, 0);
    }
ret0:
    return 0;
}
