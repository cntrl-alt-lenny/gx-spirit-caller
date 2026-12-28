#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"

enum { GRAND_TIKI_ELDER = 0x13e5, MELCHID_THE_FOUR_FACE_BEAST = 0x13e7 };

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_IsZoneUsable(int player, int slot);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanTributeForSummon(int player, int slotPlayer, int slot);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);

int Ov002_FilterTributeForCard5097(int player, int area, int index) {
    int slot = area + index;
    int i;
    u16 location;
    int card;
    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    if (SUMMON.specialSummon) {
        if (Ov002_CanTribute(SUMMON.player, player, slot) == 0) {
            return 0;
        }
    } else {
        if (Ov002_CanTributeForSummon(SUMMON.player, player, slot) == 0) {
            return 0;
        }
    }
    if (SUMMON.count == 0) {
        card = Ov002_GetSlotCardId(player, slot);
        switch (card) {
        case GRAND_TIKI_ELDER:
        case MELCHID_THE_FOUR_FACE_BEAST:
            return PICK_TARGET_MASK;
        default:
            return 0;
        }
    }
    for (i = 0; i < SUMMON.count; i++) {
        location = (u8)player | ((u8)slot << 8);
        if (location == SUMMON.list[i]) {
            return 0;
        }
    }
    if (Ov002_CountFreeMonsterZones(SUMMON.player) == 0) {
        if ((SUMMON.list[0] & 0xff) != SUMMON.player ||
                Ov002_IsZoneUsable(SUMMON.list[0] & 0xff, (SUMMON.list[0] >> 8) & 0xff) == 0) {
            if (player != SUMMON.player || Ov002_IsZoneUsable(player, slot) == 0) {
                return 0;
            }
        }
    }
    return PICK_TARGET_MASK;
}
