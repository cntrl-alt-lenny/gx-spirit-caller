#include "../game/ov002_ai.h"
#include "../game/ov002_prediction.h"

int Ov002_AiShouldRemoveSelectedMonster(Ov002Effect *effect) {
    unsigned short local;
    int lo, hi;

    if (Ov002_AiCompareBoards(effect->player) > 0) {
        return 0;
    }
    if (Ov002_FindExtremeMonsterStat(effect, &local) < 0) {
        return 0;
    }
    lo = local & 0xff;
    if (lo == effect->player) {
        return 0;
    }
    hi = (local >> 8) & 0xff;
    return Ov002_IsSlotUnaffectedByEffect(effect, lo, hi) == 0;
}
