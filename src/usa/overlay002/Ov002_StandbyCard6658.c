#include "../game/ov002_tables.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_events.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"

int Ov002_StandbyCard6658(int turnPlayer) {
    int savedValue = Ov002_GetCurrentTurnEffectValue(turnPlayer, PLAYER_EFFECTS, 0x1a02);
    if (savedValue >= 0) {
        u32 trigger;
        Ov002_QueueUpdateEffectNodeToClear(turnPlayer, PLAYER_EFFECTS, 0x1a02, savedValue);
        trigger = ((turnPlayer << 31) & 0x80000000) |
                  ((EVENT_STANDBY << 25) | 0x400000 | (NO_EFFECT_SLOT << 16) | 0x1a02);
        Ov002_TryTriggerEffect(trigger, 0, savedValue);
        return 0;
    }
    return 1;
}
