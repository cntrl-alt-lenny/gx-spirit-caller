#include "../game/ov002_turn.h"
#include "../game/ov002_events.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"

int Ov002_TriggerEndPhaseGraveEffect(int turnPlayer, int effectId) {
    int side;

    for (side = 0; side < 2; side++) {
        int player = turnPlayer ^ side;
        int copy = Ov002_GetSlotEffectValue(player, PLAYER_EFFECTS, effectId);
        if (copy > 0) {
            u32 packed = ((unsigned)(player << 31) & 0x80000000u) | (0x400000 | (GRAVE << 16)) |
                         (EVENT_END_PHASE << 25) | (u16)effectId;
            Ov002_TryTriggerEffect(packed, (u16)copy, 0);
            Ov002_QueueRemoveSlotEffect(player, PLAYER_EFFECTS, effectId, 0);
            return 0;
        }
    }
    return 1;
}
