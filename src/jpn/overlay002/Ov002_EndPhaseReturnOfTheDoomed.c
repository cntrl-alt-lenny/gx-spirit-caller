#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

int Ov002_EndPhaseReturnOfTheDoomed(int turnPlayer) {
    if (Ov002_SlotHasEffect(turnPlayer, PLAYER_EFFECTS, RETURN_OF_THE_DOOMED)) {
        Ov002_TryTriggerEffect(((turnPlayer << 31) & 0x80000000) |
                                       ((EVENT_END_PHASE << 25) | 0x400000 |
                                               (NO_EFFECT_SLOT << 16) | RETURN_OF_THE_DOOMED),
                0, 0);
        Ov002_QueueRemoveSlotEffect(turnPlayer, PLAYER_EFFECTS, RETURN_OF_THE_DOOMED, 0);
        return 0;
    }
    return 1;
}
