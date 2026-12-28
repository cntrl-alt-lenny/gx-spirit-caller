#include "../game/ov002_chain.h"

extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);
extern u32 Ov002_GetSlotMaskWhere(void *effect, Ov002SlotTest test);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern int Ov002_FitsSlotDestroyAllMonsters(Ov002Effect *effect, int player, int slot);

int Ov002_ResolveGrandConvergence(Ov002Effect *effect) {
    Ov002_BeginEventGroup();
    Ov002_DealEffectDamage(effect, 1 - effect->player, 300);
    Ov002_DestroySlots(effect,
            Ov002_GetSlotMaskWhere(effect, (Ov002SlotTest)Ov002_FitsSlotDestroyAllMonsters));
    Ov002_EndEventGroup();
    return 0;
}
