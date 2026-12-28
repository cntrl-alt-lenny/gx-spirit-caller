#include "../game/ov002_effect_steps.h"

extern void Ov002_FlipCardByEffect(const Ov002Effect *effect, int player, int slot, int checkFlip);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern void Ov002_QueueSendCardId(int player, int cardId);
extern void Ov002_QueueWait(int threshold);
extern void Ov002_UpdatePumpking(int standbyPlayer, int skip);
extern int Ov002_GetSlotDefense(int player, int slot);
extern int Ov002_TryDestroySlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);

int Ov002_ResolveAcidTrapHole(Ov002Effect *effect) {
    int target, player, slot, id;

    if (effect->effectNegated) {
        return 0;
    }
    target = Ov002_GetTargetSlot(effect, 0);
    player = target & 0xff;
    slot = (int)(u16)target >> 8;
    slot = slot & 0xff;
    id = DUEL.players[player & 1].slots[(short)slot].card.id;
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_IsTargetStillThere(effect, 0, 0) &&
                DUEL.players[player & 1].slots[(short)slot].value != 0 &&
                DUEL.players[player & 1].slots[(short)slot].active == 0) {
            Ov002_BeginEventGroup();
            Ov002_FlipCardByEffect(effect, player, slot, 1);
            Ov002_QueueSetSlotFlag(player, slot, 2, 1);
            return 0x7f;
        }
        return 0;
    case 0x7f:
        Ov002_QueueSendCardId(player, id);
        Ov002_QueueWait(30);
        Ov002_UpdatePumpking(-1, 0);
        return 0x7e;
    case 0x7e:
        if (Ov002_GetSlotDefense(player, slot) > 2000) {
            Ov002_FlipCardByEffect(effect, player, slot, 0);
            Ov002_QueueSetSlotFlag(player, slot, 2, 0);
        } else {
            Ov002_TryDestroySlot(effect, player, slot);
        }
        Ov002_EndEventGroup();
        return 1;
    }
    return 0;
}
