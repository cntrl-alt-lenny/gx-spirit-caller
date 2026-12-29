#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_materials.h"
#include "../game/ov002_summon_rules.h"

int Ov002_FilterLowLevelOpposingTribute(int player, int area, int index) {
    int slot = area + index;
    int opponent;

    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }

    opponent = 1 - SUMMON.player;
    if (player != opponent) {
        return 0;
    }

    if (gOv002_Duel.players[player & 1].slots[slot].faceUp == 0) {
        return 0;
    }

    if (Ov002_CanTribute(player, player, slot) == 0) {
        return 0;
    }

    if (Ov002_GetSlotLevel(player, slot) > 3) {
        return 0;
    }
    return PICK_TARGET_MASK;
}
