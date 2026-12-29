#include "game/ov002_effect_cards.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_end_phase.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"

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
