#include "../game/ov002_summon.h"

enum { MASK_OF_RESTRICT = 0x13f2 };

extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountFreeMonsterZonesUncapped(int self);
extern int Ov002_GetHandCardLevel(int side, int copy);
extern int Ov002_CountEnabledSpellTrapsCounterAtLeast(int player, int id, int minimum);

int Ov002_CanUseAncientGearCastle(int player, int copy) {
    if (Ov002_CountActiveCards(MASK_OF_RESTRICT) > 0) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZonesUncapped(player) == 0) {
        goto fail;
    }
    {
        int level = Ov002_GetHandCardLevel(player, copy);

        if (level < 5) {
            goto fail;
        }

        {
            int counters = (level >= 7) ? 1 : 0;

            counters += 1;

            return Ov002_CountEnabledSpellTrapsCounterAtLeast(
                           player, ANCIENT_GEAR_CASTLE, counters) > 0
                           ? 1
                           : 0;
        }
    }

fail:
    return 0;
}
