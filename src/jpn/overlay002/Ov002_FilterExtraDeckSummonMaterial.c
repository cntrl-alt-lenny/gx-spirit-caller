#include "../game/ov002_chain_state.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_materials.h"

/* The part of the chain workspace that lists the materials. The ID of a picked one becomes 0, the count
 * stays. */
#define MATERIALS gOv002_Chain

/* Selection filter: a card on the summoning player's field that is a wanted material. While
 * SUMMON.count is 0 and no monster zone is free, its own zone must be usable. */
int Ov002_FilterExtraDeckSummonMaterial(int player, int area, int index) {
    int cardId;
    int i;
    int slot = area + index;
    if (slot > FIELD_SLOT) {
        return 0;
    }
    if (player != SUMMON.player) {
        return 0;
    }
    cardId = Ov002_GetSlotCardId(player, slot);
    if (cardId == 0) {
        return 0;
    }
    if (Ov002_IsSlotProhibited(player, slot) != 0) {
        return 0;
    }
    if (SUMMON.count == 0) {
        if (Ov002_CountFreeMonsterZones(SUMMON.player) == 0) {
            if (Ov002_IsZoneUsable(player, slot) == 0) {
                return 0;
            }
        }
    }
    for (i = 0; i < MATERIALS.summonValue6a4; i++) {
        if (cardId == MATERIALS.materialCodes[i]) {
            return PICK_TARGET_MASK;
        }
    }
    return 0;
}
