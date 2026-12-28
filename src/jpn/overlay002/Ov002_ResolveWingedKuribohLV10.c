#include "../game/ov002_chain.h"

extern int Ov002_GetSlotBaseAttack(int player, int slot);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_GetFittingSlots(void *effect);

int Ov002_ResolveWingedKuribohLV10(Ov002Effect *effect) {
    int i, j;
    int total = 0;
    int mask;
    Ov002_BeginEventGroup();
    mask = Ov002_DestroySlots(effect, Ov002_GetFittingSlots(effect));
    for (i = 0; i < 2; i++) {
        for (j = 0; j <= 4; j++) {
            if (mask & (1 << (j + i * 16)))
                total += Ov002_GetSlotBaseAttack(i, j);
        }
    }
    Ov002_DealEffectDamage(effect,1 - effect->player, total);
    Ov002_EndEventGroup();
    return 0;
}
