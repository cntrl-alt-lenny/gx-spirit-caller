#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"

extern int Ov002_IsZoneUsable(int player, int slot);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);

int Ov002_FilterLavaGolemTribute(int player, int area, int index) {
    int slot = area + index;
    int i;
    u16 location;
    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    if (player != 1 - SUMMON.player) {
        return 0;
    }
    if (Ov002_CanTribute(player, player, slot) == 0) {
        return 0;
    }
    if (SUMMON.count == 0) {
        if (Ov002_CountFreeMonsterZones(1 - SUMMON.player) == 0) {
            if (Ov002_IsZoneUsable(player, slot) == 0) {
                return 0;
            }
        }
    } else {
        for (i = 0; i < SUMMON.count; i++) {
            location = (u8)player | ((u8)slot << 8);
            if (location == SUMMON.list[i]) {
                return 0;
            }
        }
    }
    return PICK_TARGET_MASK;
}
