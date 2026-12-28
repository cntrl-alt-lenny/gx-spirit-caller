#include "../game/ov002_chain.h"

extern int Ov002_GetSlotCounterBelowLimit(int player, int slot);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId); /* whether the player may summon the card */
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int Ov002_IsZoneUsable(int player, int slot);

/* The source can be Tributed, and the zones then open are at least as many as its counters.
 * Ov002_GetSlotCounterBelowLimit gives -1 for a full slot, and that passes the zone test. */
int Ov002_CanActivateTributeForCounterBasedSummon(Ov002Effect *effect) {
    int counters = Ov002_GetSlotCounterBelowLimit(effect->player, effect->slot);
    int freeZones;

    if (counters == 0) {
        return 0;
    }
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (Ov002_IsSummonTypeAndAttributeAllowed(effect->player, 0x1813) == 0) {
        return 0;
    }
    if (Ov002_CanTribute(effect->player, effect->player, effect->slot) == 0) {
        return 0;
    }
    freeZones = Ov002_CountFreeMonsterZonesFor(effect, effect->player);
    return counters <= freeZones + Ov002_IsZoneUsable(effect->player, effect->slot);
}
