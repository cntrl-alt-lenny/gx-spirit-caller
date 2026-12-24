#include "../game/ov002_duel.h"

struct Ov002Self;

extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern int Ov002_TryChangePosition(struct Ov002Self *self, int player, int idx, int arg3, int arg4);
int func_ov002_0221ae20(struct Ov002Self *self) {
    int side;
    for (int j, i = 0; i < 2; i++) {
        side = data_ov002_022cf08c.turnPlayer ^ i;
        for (j = 0; j < 5; j++) {
            if (func_ov002_02257564((int)self, side, j)) {
                Ov002_TryChangePosition(self, side, j, 0, 0);
            }
        }
    }
    return 0;
}
