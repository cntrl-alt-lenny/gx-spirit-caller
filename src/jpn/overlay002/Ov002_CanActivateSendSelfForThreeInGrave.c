#include "../game/ov002_chain.h"

extern int Ov002_CanSlotGoToGrave(int player, int index);
extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int Ov002_IsZoneUsable(int player, int slot);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_CountInGrave(int side, u32 id);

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
    if (Ov002_CountInGrave(effect->player, 0x189e) == 0) {
        return 0;
    }
    if (Ov002_CountInGrave(effect->player, 0x18a0) == 0) {
        return 0;
    }
    if (Ov002_CountInGrave(effect->player, 0x189f) != 0) {
        return 2;
    }
    return 0;
}
