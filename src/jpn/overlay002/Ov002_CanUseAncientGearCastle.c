#include "game/ov002_effect_cards.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanUseAncientGearCastle(int player, int copy) {
    if (Ov002_CountActiveCards(MASK_OF_RESTRICT) > 0) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZonesUncapped(player) != 0) {
        int level = Ov002_GetHandCardLevel(player, copy);

        if (level >= 5) {
            int counters = (level >= 7) ? 1 : 0;

            counters += 1;

            return Ov002_CountEnabledSpellTrapsCounterAtLeast(
                           player, ANCIENT_GEAR_CASTLE, counters) > 0
                           ? 1
                           : 0;
        }
    }
    return 0;
}
