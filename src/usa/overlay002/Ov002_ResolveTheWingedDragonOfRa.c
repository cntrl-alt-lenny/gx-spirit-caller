#include "../game/ov002_effect_steps.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_queue.h"

int Ov002_ResolveTheWingedDragonOfRa(Ov002Effect *effect) {
    switch (effect->targets[2]) {
    case 1:
        if (Ov002_IsTargetStillThere(effect, 0, 0)) {
            int packed = (u16)Ov002_GetTargetSlot(effect, 0);
            int player = packed & 0xff;
            int slot = ((u16)packed >> 8) & 0xff;
            if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
                if (Ov002_CanEffectDestroySlot(effect, player, slot, 1)) {
                    Ov002_RemoveSlotFromPlay(effect, player, slot, 2);
                }
            }
        }
        return 0;
    case 2: {
        Ov002CardWord *card = &DUEL.players[effect->player & 1].slots[effect->slot].card;
        if (effect->copy != card->player + (card->index << 1)) {
            return 0;
        }
        if (DUEL.players[effect->player & 1].slots[effect->slot].active == 0) {
            return 0;
        }
        Ov002_QueueSetSlotCounter(effect->player, effect->slot, effect->targets[0]);
    }
        return 0;
    }
    return 0;
}
