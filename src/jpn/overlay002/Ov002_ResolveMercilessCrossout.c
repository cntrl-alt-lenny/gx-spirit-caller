#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_SendSlotToGrave(Ov002Effect *effect, int player, int slot);
extern void Ov002_RequestMercilessCrossoutHandSend(int player, int opposingEffect, int count);

int Ov002_ResolveMercilessCrossout(Ov002Effect *effect) {
    int target, player, slot;
    int other;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_IsTargetStillThere(effect, 0, 0)) {
            target = Ov002_GetTargetSlot(effect, 0);
            player = (u8)target;
            slot = (u8)((u16)target >> 8);
            if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
                Ov002_SendSlotToGrave(effect, player, slot);
                return 0x7f;
            }
        }
        return 0;
    case 0x7f:
        other = 1 - effect->player;
        if (DUEL.players[other & 1].handCount) {
            Ov002_RequestMercilessCrossoutHandSend(other, 1, 1);
        }
        return 0;
    }
    return 0;
}
