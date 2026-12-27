#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

enum { PROTECTOR_OF_THE_SANCTUARY = 0x178b };

extern int Ov002_GetSlotEffectValueByKind(int player, int slot, int effectId, int kind);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountSlotEffectsByKind(int player, int slot, int effectId, int kind);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern void Ov002_QueueRemoveSlotEffectByKind(int player, int slot, int effect, int kind, int all);

int Ov002_EndPhaseSuperRejuvenation(int turnPlayer) {
    int i = TURN.scanIndex;

    if ((unsigned)i >= 2) {
        goto done;
    }
    do {
        int player = turnPlayer ^ i;
        int copy = Ov002_GetSlotEffectValueByKind(player, PLAYER_EFFECTS, SUPER_REJUVENATION, 1);
        if (copy > 0) {
            if (Ov002_CountActiveCardsOf(1 - player, PROTECTOR_OF_THE_SANCTUARY, -1) == 0) {
                int kindOneCount =
                        Ov002_CountSlotEffectsByKind(player, PLAYER_EFFECTS, SUPER_REJUVENATION, 1);
                int kindTwoCount =
                        Ov002_CountSlotEffectsByKind(player, PLAYER_EFFECTS, SUPER_REJUVENATION, 2);
                int drawCount = kindOneCount * kindTwoCount;
                if (drawCount != 0) {
                    int packed = (player << 31) & (int)0x80000000;
                    packed |= ((EVENT_END_PHASE << 25) | 0x400000 | (NO_EFFECT_SLOT << 16) |
                               SUPER_REJUVENATION);
                    Ov002_TryTriggerEffect(packed, (u16)copy, drawCount);
                    Ov002_QueueRemoveSlotEffectByKind(
                            player, PLAYER_EFFECTS, SUPER_REJUVENATION, 2, 1);
                    return 0;
                }
            }
        }
        i = TURN.scanIndex + 1;
        TURN.scanIndex = i;
    } while ((unsigned)i < 2);
done:
    return 1;
}
