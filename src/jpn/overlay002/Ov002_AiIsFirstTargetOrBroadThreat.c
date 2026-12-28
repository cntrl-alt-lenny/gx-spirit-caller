#include "../game/ov002_ai.h"

extern u16 Ov002_GetTargetSlot(Ov002Effect *, int);
extern int Ov002_GetSpellTrapThreatClass(Ov002Effect *effect);

int Ov002_AiIsFirstTargetOrBroadThreat(Ov002Effect *effect, Ov002Effect *previous) {
    int target;
    unsigned short packed;
    u8 slot;
    int i;

    if (!previous) {
        return 0;
    }
    switch (previous->targetCount) {
    default:
        for (i = 0; i < previous->targetCount; i++) {
            target = Ov002_GetTargetSlot(previous, 0);
            packed = (unsigned short)target;
            slot = (u8)(packed >> 8);
            return (target & 0xff) == effect->player && slot == effect->slot;
        }
        break;
    case 0:
        if (Ov002_GetSpellTrapThreatClass(previous) >= 4) {
            return 1;
        }
        break;
    }
    return 0;
}
