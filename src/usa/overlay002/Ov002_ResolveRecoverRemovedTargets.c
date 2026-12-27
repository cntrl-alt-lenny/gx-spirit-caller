#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInRemoved(u32, u32);
extern int func_ov002_021d7df4(Ov002Effect *self, int player, void *slot);

int Ov002_ResolveRecoverRemovedTargets(Ov002Effect *effect) {
    if (effect->unk7) {
        int value = Ov002_GetTargetCopy(effect, effect->unk7 - 1);
        int index = Ov002_FindInRemoved(effect->player, value);
        if (index >= 0) {
            func_ov002_021d7df4(effect, effect->player, ((char *)&DUEL) + (effect->player & 1) *
                    0x868 + 0x5d0 + index * 4);
        }
        effect->unk7 = (u16)(effect->unk7 + 0xffff);
        return 0x80;
    }
    return 0;
}
