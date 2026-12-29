#include "../game/ov002_turn.h"
#include "../game/ov002_events.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"

int Ov002_TriggerSavedStandbyEffect(int player, int area, int effectId) {
    int savedValue = Ov002_GetCurrentTurnEffectValue(player, PLAYER_EFFECTS, effectId);
    if (savedValue >= 0) {
        Ov002_QueueUpdateEffectNodeToClear(player, PLAYER_EFFECTS, effectId, savedValue);
        Ov002_TryTriggerEffect(((unsigned)player << 31 & 0x80000000) |
                                       ((EVENT_STANDBY << 25) | 0x400000) |
                                       (((unsigned)area << 16) & 0x001f0000) | (u16)effectId,
                (u16)savedValue, 0);
        return 0;
    } else {
        return 1;
    }
}
