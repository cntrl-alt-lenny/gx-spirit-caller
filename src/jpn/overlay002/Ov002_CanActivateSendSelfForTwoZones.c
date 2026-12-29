#include "../game/ov002_chain.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_rules.h"

/* This card can go to the Grave, that leaves two monster zones for Special Summons and the Deck
 * has two cards or more. */
int Ov002_CanActivateSendSelfForTwoZones(Ov002Effect *effect) {
    if (Ov002_CanSlotGoToGrave(effect->player, effect->slot) == 0) {
        return 0;
    }

    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }

    int freeZones = Ov002_CountFreeMonsterZonesFor(effect, effect->player);
    int ownZone = Ov002_IsZoneUsable(effect->player, effect->slot);
    if (freeZones + ownZone < 2) {
        return 0;
    }

    unsigned int deckCount = DUEL.players[effect->player & 1].deckCount;
    return deckCount >= 2;
}
