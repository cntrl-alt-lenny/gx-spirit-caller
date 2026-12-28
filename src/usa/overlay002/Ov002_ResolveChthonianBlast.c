#include "../game/ov002_chain.h"

extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_ResolveDestroyByExtremeStat(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_ResolveChthonianBlast(Ov002Effect *effect, Ov002Effect *previous) {
    int result;
    if (EFFECTS.resolveResult != 0x78) {
        return Ov002_ResolveDestroyByExtremeStat(effect, previous);
    }
    Ov002_BeginEventGroup();
    Ov002_DestroySlots(effect, EFFECTS.targetIndex);
    Ov002_DealEffectDamage(effect, 1 - effect->player, (unsigned)effect->targets[0] >> 1);
    result = Ov002_DealEffectDamage(effect, effect->player,
            (unsigned)effect->targets[0] >> 1);
    Ov002_EndEventGroup();
    return 0;
}
