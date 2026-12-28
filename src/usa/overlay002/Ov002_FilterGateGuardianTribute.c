#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_IsZoneUsable(int player, int slot);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);

/* With a full row, check this tribute, earlier picks and the remaining required IDs for space. */
int Ov002_FilterGateGuardianTribute(int player, int area, int index) {
    int slot = area + index;
    int i, otherSlot;
    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    if (Ov002_CanTribute(SUMMON.player, player, slot) == 0) {
        return 0;
    }
    if (Ov002_GetSlotCardId(player, slot) != SUMMON.count + SANGA_OF_THE_THUNDER) {
        return 0;
    }
    if (player != SUMMON.player) {
        if (SLOT(player, slot).faceUp == 0) {
            return 0;
        }
    }
    if (Ov002_CountFreeMonsterZones(SUMMON.player) == 0) {
        if (player == SUMMON.player) {
            if (Ov002_IsZoneUsable(player, slot) != 0) {
                return PICK_TARGET_MASK;
            }
        }
        for (i = 0; i < SUMMON.count; i++) {
            int location = SUMMON.list[i];
            if ((location & 0xff) == SUMMON.player) {
                if (Ov002_IsZoneUsable(location & 0xff, (location >> 8) & 0xff) != 0) {
                    return PICK_TARGET_MASK;
                }
            }
        }
        for (i = SUMMON.count + 1; i < 3; i++) {
            for (otherSlot = 0; otherSlot <= LAST_MONSTER_SLOT; otherSlot++) {
                if (Ov002_GetSlotCardId(SUMMON.player, otherSlot) == i + SANGA_OF_THE_THUNDER) {
                    if (Ov002_CanTribute(SUMMON.player, SUMMON.player, otherSlot) != 0) {
                        if (Ov002_IsZoneUsable(SUMMON.player, otherSlot) != 0) {
                            return PICK_TARGET_MASK;
                        }
                    }
                }
            }
        }
        return 0;
    }
    return PICK_TARGET_MASK;
}
