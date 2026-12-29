#include "../game/ov002_ai.h"
#include "../game/ov002_ai_event.h"

int Ov002_AiIsPreviousOpposingLinkTarget(int player, int slotIndex) {
    Ov002Effect *previous = EFFECTS.effect - 1;
    int i;

    if (previous != 0 && previous->player != player) {
        for (i = 0; i < previous->targetCount; i++) {
            unsigned int packed = Ov002_GetTargetSlot(previous, i);
            int targetPlayer = packed & 0xff;
            int targetSlot = ((unsigned short)packed >> 8) & 0xff;
            if (targetPlayer == player && targetSlot == slotIndex) {
                return 1;
            }
        }
    }
    return 0;
}
