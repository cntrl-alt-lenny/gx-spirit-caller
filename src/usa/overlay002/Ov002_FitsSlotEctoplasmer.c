#include "../game/ov002_turn_view.h"
#include "../game/ov002_summon_rules.h"
#include "../game/ov002_battle.h"

struct Ov002Effect;
int Ov002_FitsSlotEctoplasmer(struct Ov002Effect *unusedEffect, int side, int idx) {
    if (Ov002_CanTribute(data_ov002_022d008c.turnPlayer, side, idx) == 0) {
        return 0;
    }
    return ACTIVE(PLAYER_OFFSET(side), idx) != 0;
}
