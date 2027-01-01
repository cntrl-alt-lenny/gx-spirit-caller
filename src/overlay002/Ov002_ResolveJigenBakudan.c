#include "game/ov002_chain.h"
#include "game/ov002_turn.h"
#include "game/ov002_costs.h"
#include "game/ov002_leave_field.h"
#include "game/ov002_queue.h"
#include "game/ov002_slot_stats.h"

int Ov002_ResolveJigenBakudan(Ov002Effect *effect) {
    int i;
    int sum;
    Ov002Slot *slots;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->event == EVENT_STANDBY) {
        sum = 0;
        for (i = 0; i < 5; i++) {
            slots = DUEL.players[effect->player & 1].slots;
            if (slots[i].card.id != 0) {
                sum += Ov002_GetSlotAttack(effect->player, i);
            }
        }
        Ov002_DestroySlots(effect, 0x1f << (effect->player << 4));
        Ov002_DealEffectDamage(effect,1 - effect->player, (sum + 1) >> 1);
    } else {
        Ov002_QueueSetSlotFlag(effect->player, effect->slot, 5, 1);
    }
    return 0;
}
