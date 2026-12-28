#include "../game/ov002_effect.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_HasSameName(int first, int second);
extern int Ov002_IsSlotUnaffectedByEffect(Ov002Effect *effect, int player, int slot);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Ov002_ResolveDestroyFittingSlots(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_ResolveBurstStreamOfDestruction(Ov002Effect *effect, Ov002Effect *previous) {
    int i;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->event != 0x23) {
        for (i = 0; i <= 4; i++) {
            if (Card_HasSameName(Ov002_GetSlotCardId(effect->player, i), 0xfa7) != 0
                && Ov002_IsSlotUnaffectedByEffect(effect, effect->player, i) != 0) {
                Ov002_QueueAddSlotEffect(effect->player, i, effect->id, 1, 0);
            }
        }
        Ov002_AddPlayerEffect(effect->player, effect->id, 1, 0);
    }
    return Ov002_ResolveDestroyFittingSlots(effect, previous);
}
