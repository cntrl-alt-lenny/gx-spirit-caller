#include "../game/ov002_turn.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_rules.h"

int Ov002_HasFreeOrTributableMonsterZone(int player, int useGeneralTributeCheck) {
    int slot;

    if (Ov002_FindFreeMonsterZone(player) >= 0) {
        return 1;
    }

    for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
        int canTribute;
        if (useGeneralTributeCheck > 0) {
            canTribute = Ov002_CanTribute(player, player, slot);
        } else {
            canTribute = Ov002_CanTributeForSummon(player, player, slot);
        }

        if (canTribute != 0) {
            if (Ov002_IsZoneUsable(player, slot) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
