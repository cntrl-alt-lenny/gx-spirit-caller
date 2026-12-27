#include "../game/ov002_ai.h"

extern char data_ov002_022cf1a8[];
extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, int player);
extern int func_ov002_0228c350(int player);
extern int Ov002_CountMonsters(int);
extern int Ov002_AiCompareBoards(int player);

int Ov002_AiShouldClearBothMonsterRows(Ov002Effect *effect) {
    unsigned int side = effect->player;

    if ((*(unsigned int *)(data_ov002_022cf1a8 + (side & 1) * (int)sizeof(Ov002Player)) >> 17) &
            1) {
        return 0;
    }
    if (Ov002_CountFittingSlotsOf(effect, 1 - side) == 0) {
        return 0;
    }
    if (func_ov002_0228c350(effect->player) != 0) {
        return 1;
    }
    if (Ov002_CountMonsters(effect->player) == 0) {
        if (Ov002_CountMonsters(1 - effect->player) >= 2) {
            return 1;
        }
    }
    return Ov002_AiCompareBoards(effect->player) < -2;
}
