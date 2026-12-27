#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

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
