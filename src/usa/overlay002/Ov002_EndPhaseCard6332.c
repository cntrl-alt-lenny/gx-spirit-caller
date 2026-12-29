#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_end_phase.h"
#include "../game/ov002_events.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"

int Ov002_EndPhaseCard6332(int turnPlayer) {
    int side;

    for (side = 0; side < 2; side++) {
        int player = turnPlayer ^ side;
        int savedCopy = Ov002_GetSlotEffectValue(player, PLAYER_EFFECTS, 0x18bc);
        if (savedCopy > 0) {
            int owner = savedCopy & 1;
            int swapPlayer = (owner != player) ? 1 : 0;
            int ownerBit = owner << 31;
            int copy = (unsigned)(savedCopy << 16) >> 16;
            int swapBit = swapPlayer << 24;
            int packed;
            ownerBit = ownerBit & 0x80000000;
            ownerBit = ownerBit | (EVENT_END_PHASE << 25);
            swapBit = swapBit & 0x1000000;
            packed = ownerBit | swapBit;
            packed = packed | (0x400000 | (REMOVED << 16) | 0x18bc);
            Ov002_TryTriggerEffect(packed, copy, 0);
            Ov002_QueueRemoveSlotEffect(player, PLAYER_EFFECTS, 0x18bc, 0);
            return 0;
        }
    }
    return 1;
}
