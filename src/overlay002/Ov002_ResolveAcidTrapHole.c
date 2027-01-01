#include "game/ov002_effect_steps.h"
#include "game/ov002_display_commands.h"
#include "game/ov002_events.h"
#include "game/ov002_leave_field.h"
#include "game/ov002_queue.h"
#include "game/ov002_recheck.h"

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
                DUEL.players[player & 1].slots[(short)slot].battlePosition != 0 &&
                DUEL.players[player & 1].slots[(short)slot].faceUp == 0) {
            Ov002_BeginEventGroup();
            Ov002_FlipCardByEffect(effect, player, slot, 1);
            Ov002_QueueSetSlotFlag(player, slot, SLOT_SUMMON_PENDING_BIT, 1);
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
            Ov002_QueueSetSlotFlag(player, slot, SLOT_SUMMON_PENDING_BIT, 0);
        } else {
            Ov002_TryDestroySlot(effect, player, slot);
        }
        Ov002_EndEventGroup();
        return 1;
    }
    return 0;
}
