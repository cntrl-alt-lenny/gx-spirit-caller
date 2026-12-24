#include "../game/ov002_duel.h"

typedef int (*StepFn)(int);

extern StepFn gOv002_BattleSteps[];

int Ov002_RunBattleStep(int a)
{
    StepFn fn = gOv002_BattleSteps[data_ov002_022cf08c.battleStep];
    if (fn != 0) {
        if (fn(a)) {
            data_ov002_022cf08c.battleStepState = 0;
            data_ov002_022cf08c.battleStep = data_ov002_022cf08c.battleStep + 1;
        }
        return 0;
    }
    return 1;
}
