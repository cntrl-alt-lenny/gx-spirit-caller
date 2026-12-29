#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_selection.h"

int Ov002_FilterRequestPlayerMonster(int player, int area, int index) {
    int slot;
    slot = area + index;
    if (player != TURN.requestPlayer) {
        return 0;
    }
    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    return SLOT(player, slot).card.id ? PICK_TARGET_MASK : 0;
}
