#include "../game/ov002_effect.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_chain_state.h"
#include "../game/ov002_event_detail.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

int Ov002_FitsSlotChainDisappearance(Ov002Effect *obj, int side, int state) {
    u32 i;
    if (gOv002_Duel.players[side & 1].slots[state].card.id == 0) {
        return 0;
    }
    if (state >= 5) {
        return 0;
    }
    if (gOv002_Duel.players[side & 1].slots[state].active == 0) {
        return 0;
    }
    if (Ov002_GetSlotAttack(side, state) > 1000) {
        return 0;
    }
    if (obj->targets[0] == 0) {
        for (i = 0; i < gOv002_Chain.eventCount; i++) {
            switch (gOv002_Chain.events[i]) { case 6: case 7: case 8:
                if (side == gOv002_Chain_EventDetails[i].player &&
                    state == gOv002_Chain_EventDetails[i].slot) {
                    return 1;
                }
            }
        }
    } else {
        return Ov002_SlotHasEffectValue(side, state, EFFECT_KEY_SUMMON_TARGET, obj->copy);
    }
    return 0;
}
