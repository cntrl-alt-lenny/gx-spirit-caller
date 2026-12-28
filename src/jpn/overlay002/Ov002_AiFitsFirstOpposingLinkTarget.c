#include "../game/ov002_ai.h"

extern unsigned short Ov002_GetTargetSlot(Ov002Effect *, int);
extern int Ov002_EffectFitsSlot(Ov002Effect *effect, int player, int slot);

int Ov002_AiFitsFirstOpposingLinkTarget(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    {
        if (previous->player == effect->player) {
            return 0;
        }
    }
    {
        int target = Ov002_GetTargetSlot(previous, 0);
        unsigned short packed = (unsigned short)target;
        int player = target & 0xff;
        int slot = (packed >> 8) & 0xff;
        return Ov002_EffectFitsSlot(effect, player, slot);
    }
}
