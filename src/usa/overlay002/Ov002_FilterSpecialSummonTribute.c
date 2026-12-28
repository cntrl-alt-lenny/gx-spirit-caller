#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"

extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_IsZoneUsable(int player, int slot);
extern int Ov002_MatchesSpecialSummonTribute(int player, int area, int index);

int Ov002_FilterSpecialSummonTribute(int player, int area, int index) {
    int slot = area + index;
    int i;
    u16 location;
    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (SUMMON.count == 0) {
        if (Ov002_CountFreeMonsterZones(SUMMON.player) == 0) {
            if (player != SUMMON.player) {
                return 0;
            }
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
    return Ov002_MatchesSpecialSummonTribute(player, area, index);
}
