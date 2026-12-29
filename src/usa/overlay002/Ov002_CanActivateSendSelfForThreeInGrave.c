#include "../game/ov002_chain.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_rules.h"

/* Three monsters need zones. This card leaves one, so two free zones are enough unless that zone cannot be
 * used again. Result 2 skips the later search for a target. */
int Ov002_CanActivateSendSelfForThreeInGrave(Ov002Effect *effect) {
    int freeZones, ownZoneUnusable;

    if (Ov002_CanSlotGoToGrave(effect->player, effect->slot) == 0) {
        return 0;
    }
    freeZones = Ov002_CountFreeMonsterZonesFor(effect, effect->player);
    ownZoneUnusable = Ov002_IsZoneUsable(effect->player, effect->slot) == 0;
    if (freeZones < ownZoneUnusable + 2) {
        return 0;
    }
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (Ov002_CountInGraveByExactId(effect->player, 0x189e) == 0) {
        return 0;
    }
    if (Ov002_CountInGraveByExactId(effect->player, 0x18a0) == 0) {
        return 0;
    }
    if (Ov002_CountInGraveByExactId(effect->player, 0x189f) != 0) {
        return 2;
    }
    return 0;
}
