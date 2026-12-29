#include "../game/ov002_turn.h"
#include "../game/ov002_summon_rules.h"

int Ov002_GetNormalSummonOrSetMask(int player, int copy) {
    return Ov002_GetNormalSummonOrSetMaskByMode(player, copy, 1, 0);
}
