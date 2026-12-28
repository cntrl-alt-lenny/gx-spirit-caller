#include "../game/ov002_turn.h"

extern int Ov002_GetCurrentTurnEffectValue(int player, int slot, int effectId);
extern void Ov002_QueueUpdateEffectNodeToClear(int player, int slot, int effectId, int value);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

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
