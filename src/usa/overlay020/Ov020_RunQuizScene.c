#include "../game/ov020_core.h"

#include "../game/scene2d.h"

/* Advance the shared step when its callback finishes. Return 1 at the null sentinel. */
int Ov020_RunQuizScene(void) {
    Ov020Step step = gOv020_QuizSteps[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step += 1;
        }
        return 0;
    }
    return 1;
}
