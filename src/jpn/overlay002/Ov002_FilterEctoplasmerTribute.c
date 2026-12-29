#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_summon_materials.h"
#include "../game/ov002_summon_rules.h"

int Ov002_FilterEctoplasmerTribute(int player, int area, int index) {
    int slot = area + index;
    u16 faceUp;
    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    if (Ov002_CanTribute(TURN.turnPlayer, player, slot) == 0) {
        return 0;
    }
    faceUp = ACTIVE(PLAYER_OFFSET(player), slot);
    return faceUp != 0 ? PICK_TARGET_MASK : 0;
}
