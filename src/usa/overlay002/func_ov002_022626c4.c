#include "../game/ov002_duel.h"

typedef int (*StepFn)(int);

extern StepFn data_ov002_022cb86c[];

int func_ov002_022626c4(int a)
{
    StepFn fn = data_ov002_022cb86c[data_ov002_022cf08c.battleStep];
    if (fn != 0) {
        if (fn(a)) {
            data_ov002_022cf08c.battleStepState = 0;
            data_ov002_022cf08c.battleStep = data_ov002_022cf08c.battleStep + 1;
        }
        return 0;
    }
    return 1;
}
