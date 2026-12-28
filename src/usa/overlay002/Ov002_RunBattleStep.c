#include "../game/ov002_duel.h"

typedef int (*StepFn)(int);

extern StepFn gOv002_BattleSteps[];

int Ov002_RunBattleStep(int a)
{
    StepFn fn = gOv002_BattleSteps[gOv002_Duel.battleStep];
    if (fn != 0) {
        if (fn(a)) {
            gOv002_Duel.battleStepState = 0;
            gOv002_Duel.battleStep = gOv002_Duel.battleStep + 1;
        }
        return 0;
    }
    return 1;
}
