#include "../game/ov002_fusion_rules.h"
#include "../game/ov002_slot_stats.h"

#define LAST_TYPE_REQUIREMENT 20

/* A requirement up to 20 is a monster type, a larger one the ID of a card. */
int Ov002_SlotMatchesFusionRequirement(int requirement, int player, int slot) {
    if (requirement <= LAST_TYPE_REQUIREMENT) {
        return Ov002_GetSlotType(player, slot) == requirement;
    }
    return Ov002_SlotMatchesCardName(player, slot, requirement);
}
