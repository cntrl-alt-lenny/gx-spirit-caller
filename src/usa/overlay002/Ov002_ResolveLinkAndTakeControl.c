#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_RequestChangeControl(int player, int slot);

int Ov002_ResolveLinkAndTakeControl(Ov002Effect *effect) {
    int owner = effect->player & 1;
    int slot = effect->slot;
    Ov002CardWord *e = &DUEL.players[owner].slots[slot].card;
    int packed;
    int targetPlayer, targetSlot;

    if (effect->copy != COPY_AT(e)) {
        return 0;
    }
    if (DUEL.players[owner].slots[slot].faceUp == 0) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, 0)) {
        packed = Ov002_GetTargetSlot(effect, 0);
        targetPlayer = (u8)packed;
        targetSlot = (u8)((u16)packed >> 8);
        if (Ov002_EffectStillFitsSlot(effect, targetPlayer, targetSlot)) {
            owner = effect->player;
            Ov002_QueueAddSlotEffect(targetPlayer, targetSlot, (u8)owner | ((u8)effect->slot << 8),
                    6, effect->player);
            Ov002_RequestChangeControl(targetPlayer, targetSlot);
        }
    }
    return 0;
}
