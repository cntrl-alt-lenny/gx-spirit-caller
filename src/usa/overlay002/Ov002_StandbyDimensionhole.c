#include "../game/ov002_tables.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_events.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"

int Ov002_StandbyDimensionhole(int turnPlayer) {
    int savedValue = Ov002_GetSlotEffectValue(turnPlayer, PLAYER_EFFECTS, DIMENSIONHOLE);
    if (savedValue >= 0) {
        Ov002_QueueRemoveSlotEffect(turnPlayer, PLAYER_EFFECTS, DIMENSIONHOLE, 0);
        Ov002_TryTriggerEffect(
                ((turnPlayer << 31) & 0x80000000) |
                        ((EVENT_STANDBY << 25) | 0x400000 | (NO_EFFECT_SLOT << 16) | DIMENSIONHOLE),
                0, savedValue);
        return 0;
    }
    return 1;
}
