#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"

extern unsigned int Card_GetAttribute(int id);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CanSlotGoToGrave(int player, int index);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_IsZoneUsable(int player, int slot);
extern int Ov002_SlotHasAttribute(int player, int slot, int bit);

int Ov002_FilterPairedSummonMaterial(int player, int area, int offset) {
    int id;
    int requiredId;
    int slot = area + offset;
    int otherSlot;
    if (slot > FIELD_SLOT) {
        return 0;
    }
    if (player != SUMMON.player) {
        return 0;
    }
    id = Ov002_GetSlotCardId(player, slot);
    if (id == 0) {
        return 0;
    }
    if (Ov002_CanSlotGoToGrave(player, slot) == 0) {
        return 0;
    }
    if (SUMMON.count == 0) {
        switch (SUMMON.card) {
        case 0x196b:
            requiredId = 0x18bf;
            break;
        case 0x196c:
            requiredId = 0x18c0;
            break;
        case 0x196d:
            requiredId = 0x18c1;
            break;
        case 0x196e:
            requiredId = 0x18c2;
            break;
        }
        if (id == requiredId) {
            for (otherSlot = 0; otherSlot <= LAST_MONSTER_SLOT; otherSlot++) {
                if (otherSlot != slot && Ov002_SlotHasAttribute(player, otherSlot,
                                                 Card_GetAttribute(SUMMON.card)) != 0) {
                    if (Ov002_CountFreeMonsterZones(player) != 0 ||
                            Ov002_IsZoneUsable(player, slot) != 0 ||
                            Ov002_IsZoneUsable(player, otherSlot) != 0) {
                        return PICK_TARGET_MASK;
                    }
                }
            }
        }
    } else {
        if (SUMMON.list[0] != (u16)((u8)player | ((u8)slot << 8))) {
            if (Ov002_SlotHasAttribute(player, slot, Card_GetAttribute(SUMMON.card)) != 0) {
                if (Ov002_CountFreeMonsterZones(player) != 0 ||
                        Ov002_IsZoneUsable(player, slot) != 0 ||
                        Ov002_IsZoneUsable(player, (u8)(SUMMON.list[0] >> 8)) != 0) {
                    return PICK_TARGET_MASK;
                }
            }
        }
    }
    return 0;
}
