#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"

extern const int gOv002_ValkyrionTributeFilterIds[];

extern int Ov002_FindSlotByCopy(int copy);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_IsZoneUsable(int player, int slot);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);

/* A hand tribute is possible only if another choice leaves a usable monster zone. */
int Ov002_FilterValkyrionTheMagnaWarriorTribute(int player, int area, int index) {
    int requiredId = gOv002_ValkyrionTributeFilterIds[SUMMON.count];
    int mustFreeZone = 0;
    int i, otherSlot;
    int slot;
    if (Ov002_CountFreeMonsterZones(SUMMON.player) == 0) {
        mustFreeZone = 1;
        for (i = 0; i < SUMMON.count; i++) {
            int location = Ov002_FindSlotByCopy(SUMMON.refs[i]);
            if (location >= 0 && (u8)location == SUMMON.player) {
                if (Ov002_IsZoneUsable((u8)location, (u8)((u16)location >> 8)) != 0) {
                    mustFreeZone = 0;
                }
            }
        }
        for (i = SUMMON.count + 1; i < 3; i++) {
            int nextId = gOv002_ValkyrionTributeFilterIds[i];
            for (otherSlot = 0; otherSlot <= LAST_MONSTER_SLOT; otherSlot++) {
                if (nextId == Ov002_GetSlotCardId(SUMMON.player, otherSlot) &&
                        Ov002_CanTribute(SUMMON.player, SUMMON.player, otherSlot) != 0) {
                    if (Ov002_IsZoneUsable(SUMMON.player, otherSlot) != 0) {
                        mustFreeZone = 0;
                        break;
                    }
                }
            }
        }
    }
    slot = area + index;
    if (slot <= LAST_MONSTER_SLOT) {
        if (Ov002_CanTribute(SUMMON.player, player, slot) == 0) {
            return 0;
        }
        if (player != SUMMON.player) {
            if (SLOT(player, slot).faceUp == 0) {
                return 0;
            }
        }
        if (requiredId != Ov002_GetSlotCardId(player, slot)) {
            return 0;
        }
        if (mustFreeZone != 0) {
            if (player != SUMMON.player || Ov002_IsZoneUsable(player, slot) == 0) {
                return 0;
            }
        }
        return PICK_TARGET_MASK;
    }
    if (mustFreeZone == 0 && player == SUMMON.player && area == HAND) {
        if (requiredId != DUEL.players[player & 1].hand[index].id) {
            return 0;
        }
        return PICK_TARGET_MASK;
    }
    return 0;
}
