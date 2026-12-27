#include "../game/ov002_turn.h"

extern int Ov002_GetNormalSummonOrSetMaskByMode(int player, int copy, int mode, int option);

int Ov002_GetNormalSummonOrSetMask(int player, int copy) {
    return Ov002_GetNormalSummonOrSetMaskByMode(player, copy, 1, 0);
}
