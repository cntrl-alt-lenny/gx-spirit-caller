#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_TryDestroySlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);

int Ov002_ResolveStampingDestruction(Ov002Effect *effect) {
    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        u32 target = Ov002_GetTargetSlot(effect, 0);
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov002_BeginEventGroup();
            if (Ov002_TryDestroySlot(effect, player, slot) != 0) {
                Ov002_DealEffectDamage(effect,player, 500);
            }
            Ov002_EndEventGroup();
        }
    }
    return 0;
}
