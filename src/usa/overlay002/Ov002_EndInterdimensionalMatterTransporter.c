#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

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
