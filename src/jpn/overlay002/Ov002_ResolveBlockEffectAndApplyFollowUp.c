#include "../game/ov002_effect_steps.h"

extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern void Ov002_DisableSlotCopyAndShowNegation(int player, int area, int copy);
extern int Ov002_DrawCards(int player, int count);
extern int Ov002_GetFittingSlots(void *effect);

int Ov002_ResolveBlockEffectAndApplyFollowUp(Ov002Effect *effect, Ov002Effect *previous) {
    previous->effectNegated = 1;
    switch (effect->id) {
    case 0x12f5:
        Ov002_DestroySlots(effect, 0x1f << ((1 - effect->player) * 16));
        return 0;
    case 0x12f6:
        Ov002_DisableSlotCopyAndShowNegation(previous->player, previous->slot, previous->copy);
        return 0;
    case 0x12f7: {
        int side = effect->player;
        int index = effect->slot;
        int bit = 1 << (side * 16 + index);
        int mask = 0x1f << ((1 - side) * 16);
        Ov002_DestroySlots(effect, mask | bit);
    }
        return 0;
    case 0x131c:
        Ov002_DestroySlots(effect, Ov002_GetFittingSlots(effect));
        return 0;
    case JAR_ROBBER:
        Ov002_DisableSlotCopyAndShowNegation(previous->player, previous->slot, previous->copy);
        Ov002_DrawCards(effect->player, 1);
        return 0;
    }
    return 0;
}
