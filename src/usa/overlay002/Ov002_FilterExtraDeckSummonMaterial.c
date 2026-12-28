#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"

/* The part of the chain workspace that lists the materials. The ID of a picked one becomes 0, the count
 * stays. */
typedef struct {
    char pad0[0x6a4];
    int requiredCount;
    char pad6a8[0xc];
    int wantedIds[3];
} MaterialSelection;
extern MaterialSelection gOv002_Chain;
#define MATERIALS gOv002_Chain

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_IsSlotProhibited(int player, int slot);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_IsZoneUsable(int player, int slot);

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
    for (i = 0; i < MATERIALS.requiredCount; i++) {
        if (cardId == MATERIALS.wantedIds[i]) {
            return PICK_TARGET_MASK;
        }
    }
    return 0;
}
