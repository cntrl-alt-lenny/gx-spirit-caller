#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(void *effect, int player, int slot);
extern int Ov002_ReturnSlotToHand(void *, int, int);

int Ov002_ResolveReturnTargetToHand(Ov002Effect *effect, int unusedPrevious) {
    int packed;
    int player;
    int slot;

    if (Ov002_IsTargetStillThere(effect, 0, &packed)) {
        player = packed & 0xff;
        slot = ((unsigned short)packed >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
            Ov002_ReturnSlotToHand(effect, player, slot);
        }
    }
    return 0;
}
