#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_RequestChangeControl(int player, int slot);

int Ov002_ResolveChangeTargetControl(Ov002Effect *effect) {
    int out;

    if (Ov002_IsTargetStillThere(effect, 0, &out) != 0) {
        int lo = out & 0xff;
        int hi = ((int)(u16)out >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, lo, hi) != 0) {
            int flag = 0;
            if (effect->id == ELECTROMAGNETIC_BAGWORM) {
                if (TURN.turnPlayer != effect->player) {
                    flag = 1;
                }
            }
            Ov002_QueueAddSlotEffect(lo, hi, effect->id, (u16)(((u8)(flag & 0xf) << 4) | 1),
                    effect->player);
            Ov002_RequestChangeControl(lo, hi);
        }
    }
    return 0;
}
