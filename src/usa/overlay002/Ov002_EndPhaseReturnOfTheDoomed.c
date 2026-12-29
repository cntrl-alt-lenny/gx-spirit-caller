#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_end_phase.h"
#include "../game/ov002_events.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"

int Ov002_EndPhaseReturnOfTheDoomed(int turnPlayer) {
    if (Ov002_SlotHasEffect(turnPlayer, PLAYER_EFFECTS, RETURN_OF_THE_DOOMED)) {
        Ov002_TryTriggerEffect(((turnPlayer << 31) & 0x80000000) |
                                       ((EVENT_END_PHASE << 25) | 0x400000 |
                                               (NO_EFFECT_SLOT << 16) | RETURN_OF_THE_DOOMED),
                0, 0);
        Ov002_QueueRemoveSlotEffect(turnPlayer, PLAYER_EFFECTS, RETURN_OF_THE_DOOMED, 0);
        return 0;
    }
    return 1;
}
