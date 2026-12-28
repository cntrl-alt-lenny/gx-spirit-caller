#include "../game/ov002_chain.h"

extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);

int Ov002_ResolveBlastHeldByATribute(Ov002Effect *effect) {
    int mask;

    Ov002_BeginEventGroup();
    mask = Ov002_GetFittingSlots(effect);
    if (Ov002_DestroySlots(effect, mask) != 0) {
        Ov002_DealEffectDamage(effect, 1 - effect->player, 1000);
    }
    Ov002_EndEventGroup();
    return 0;
}
