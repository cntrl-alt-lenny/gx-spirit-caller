#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_end_phase.h"
#include "../game/ov002_events.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"

int Ov002_EndPhaseStrikeNinja(int turnPlayer) {
    int i;
    for (i = 0; i < 2; i++) {
        int player = turnPlayer ^ i;
        int savedValue = Ov002_GetSlotEffectValue(player, PLAYER_EFFECTS, STRIKE_NINJA);
        if (savedValue >= 0) {
            u32 playerBit = (player << 31) & 0x80000000u;
            Ov002_QueueRemoveSlotEffect(player, PLAYER_EFFECTS, STRIKE_NINJA, 0);
            Ov002_TryTriggerEffect(playerBit | ((EVENT_END_PHASE << 25) | 0x400000 |
                                                       (REMOVED << 16) | STRIKE_NINJA),
                    (unsigned)(savedValue << 13) >> 16, savedValue);
            return 0;
        }
    }
    return 1;
}
