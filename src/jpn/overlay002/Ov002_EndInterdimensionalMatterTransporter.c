#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_end_phase.h"
#include "../game/ov002_events.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"

int Ov002_EndInterdimensionalMatterTransporter(int turnPlayer) {
    int i;
    for (i = 0; i < 2; i++) {
        int player = turnPlayer ^ i;
        int savedValue = Ov002_GetSlotEffectValue(
                player, PLAYER_EFFECTS, INTERDIMENSIONAL_MATTER_TRANSPORTER);
        if (savedValue >= 0) {
            Ov002_QueueRemoveSlotEffect(
                    player, PLAYER_EFFECTS, INTERDIMENSIONAL_MATTER_TRANSPORTER, 0);
            int packed = ((EVENT_END_PHASE << 25) | 0x400000 | (NO_EFFECT_SLOT << 16) |
                                 INTERDIMENSIONAL_MATTER_TRANSPORTER) |
                         ((unsigned)(player << 31) & 0x80000000u);
            Ov002_TryTriggerEffect(packed, 0, savedValue);
            return 0;
        }
    }
    return 1;
}
