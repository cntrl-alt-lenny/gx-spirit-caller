#include "../game/ov002_ai.h"

extern u16 Ov002_GetTargetSlot(Ov002Effect *, int);

int Ov002_AiIsPreviousOpposingLinkTarget(int player, int slotIndex) {
    Ov002Effect *previous = EFFECTS.effect - 1;
    int i;

    if (previous == 0) {
        goto fail;
    }
    if (previous->player == player) {
        goto fail;
    }
    for (i = 0; i < previous->targetCount; i++) {
        unsigned int packed = Ov002_GetTargetSlot(previous, i);
        int targetPlayer = packed & 0xff;
        int targetSlot = ((unsigned short)packed >> 8) & 0xff;
        if (targetPlayer == player && targetSlot == slotIndex) {
            return 1;
        }
    }
fail:
    return 0;
}
