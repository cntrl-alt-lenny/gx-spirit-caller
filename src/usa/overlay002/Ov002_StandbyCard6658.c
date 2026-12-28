#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

extern int Ov002_GetCurrentTurnEffectValue(int player, int slot, int effectId);
extern void Ov002_QueueUpdateEffectNodeToClear(int player, int slot, int effectId, int value);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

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
