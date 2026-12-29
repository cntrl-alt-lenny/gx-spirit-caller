#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_materials.h"
#include "../game/ov002_summon_rules.h"

extern int Card_IsDestinyHero(int id);

int Ov002_FilterTributeForCard6757(int player, int area, int index) {
    int slot = area + index;

    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }

    if (Ov002_CanTribute(SUMMON.player, player, slot) == 0) {
        return 0;
    }

    if (SUMMON.count == 0) {
        if (player != SUMMON.player) {
            if (ACTIVE(PLAYER_OFFSET(player), slot) == 0) {
                return 0;
            }
        }
        if (Card_IsDestinyHero(Ov002_GetSlotCardId(player, slot)) == 0) {
            return 0;
        }
    } else {
        u16 location;
        int i;

        for (i = 0; i < SUMMON.count; i++) {
            location = (u8)player | ((u8)slot << 8);
            if (location == SUMMON.list[i]) {
                return 0;
            }
        }
    }

    return PICK_TARGET_MASK;
}
