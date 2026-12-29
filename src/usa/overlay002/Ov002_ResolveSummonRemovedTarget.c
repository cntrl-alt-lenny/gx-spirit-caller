#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_resolve_summon.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

/* Special Summons the target if it is among the removed cards and may be summoned from there. */
int Ov002_ResolveSummonRemovedTarget(Ov002Effect *effect) {
    u32 location;
    int high;
    u16 index;
    int player;
    int area;

    if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
        return 0;
    }
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (effect->choiceCount == 1) {
        location = Ov002_FindCard(Ov002_GetTargetCopy(effect, 0));
        player = (u8)location;
        high = (u16)(location >> 16);
        index = high;
        area = (u8)((u16)location >> 8);
        if (area == REMOVED) {
            if (Ov002_CanSpecialSummonFromRemoved(effect->player, player, index) != 0) {
                Ov002_StartSpecialSummonAskPosition(effect->player, &DUEL.players[player &
                        1].removed[(u16)high], 1,
                        0);
            }
        }
    }
    return 0;
}
