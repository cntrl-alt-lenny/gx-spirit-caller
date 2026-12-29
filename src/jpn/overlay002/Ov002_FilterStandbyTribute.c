#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_selection.h"
#include "../game/ov002_summon_rules.h"

int Ov002_FilterStandbyTribute(int player, int area, int index) {
    int slot = area + index;
    if (slot <= LAST_MONSTER_SLOT && player == TURN.turnPlayer) {
        if (Ov002_CanTribute(player, player, slot) != 0 && (int)TURN.scanIndex != slot) {
            return PICK_TARGET_MASK;
        }
    }
    return 0;
}
