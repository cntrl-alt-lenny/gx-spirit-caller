#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_events.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_queue_moves.h"

/* Removes the target from play, then every card of that name in the other player's graveyard.
 * targets[2] keeps the id of the removed card for that search. */
int Ov002_ResolveKarmaCut(Ov002Effect *effect) {
    int step = EFFECTS.resolveResult;

    switch (step) {
    case RESOLVE_BEGIN: {
        int target, player, slot;

        if (Ov002_IsTargetStillThere(effect, 0, 0)) {
            target = Ov002_GetTargetSlot(effect, 0);
            player = target & 0xff;
            slot = ((u16)target >> 8) & 0xff;
            if (Ov002_EffectStillFitsSlot(effect, player, slot) &&
                    Ov002_RemoveSlotFromPlay(effect, player, slot, 0)) {
                effect->targets[2] = DUEL.players[player & 1].slots[slot].card.id;
                return 0x7f;
            }
        }
        return 0;
    }
    case 0x7f: {
        int player = effect->player;
        int other = 1 - player;

        if (Ov002_CanRemoveFromGrave(player, other) == 0) {
            return 0;
        }
        Ov002_BeginEventGroup();
        return 0x7e;
    }
    case 0x7e: {
        int index = Ov002_FindLastInGraveByName(1 - effect->player, effect->targets[2]);
        int other;

        if (index < 0) {
            return 0x7d;
        }
        other = 1 - effect->player;
        Ov002_QueueRemoveFromPlayByGraveCopy(other, &DUEL.players[other & 1].grave[index], 1);
        return 0x7e;
    }
    case 0x7d:
        Ov002_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}
