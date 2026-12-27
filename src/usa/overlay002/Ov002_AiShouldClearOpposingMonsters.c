#include "../game/ov002_ai.h"

extern int func_ov002_0228c350(int player);
extern int Ov002_AiCompareBoards(int player);
extern int Ov002_CountFittingSlotsOf(void *effect, int player);

int Ov002_AiShouldClearOpposingMonsters(Ov002Effect *effect) {
    if (func_ov002_0228c350(effect->player) != 0) {
        return 1;
    }
    if (Ov002_AiCompareBoards(effect->player) < -2) {
        return 1;
    }
    return Ov002_CountFittingSlotsOf(effect, 1 - effect->player) >= 2;
}
