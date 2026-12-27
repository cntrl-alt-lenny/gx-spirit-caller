#include "../game/ov002_ai.h"

extern int Ov002_AiCompareBoards(int player);
extern int Ov002_FindExtremeMonsterStat(Ov002Effect *, unsigned short *out);
extern int func_ov002_021c1d64(Ov002Effect *, int, int);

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
    return func_ov002_021c1d64(effect, lo, hi) == 0;
}
