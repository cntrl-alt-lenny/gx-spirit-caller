#include "game/ov002_duel.h"

typedef int (*StepFn)(int);

extern StepFn data_ov002_022cb96c[];

int func_ov002_022627ac(int a)
{
    StepFn fn = data_ov002_022cb96c[data_ov002_022cf16c.battleStep];
    if (fn != 0) {
        if (fn(a)) {
            data_ov002_022cf16c.battleStepState = 0;
            data_ov002_022cf16c.battleStep = data_ov002_022cf16c.battleStep + 1;
        }
        return 0;
    }
    return 1;
}
