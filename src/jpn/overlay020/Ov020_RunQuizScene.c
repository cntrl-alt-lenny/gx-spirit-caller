#include "../game/ov020_core.h"

typedef struct {
    char pad000[0xb6c];
    int step;
} SceneWork;

extern SceneWork gSharedState;

/* Runs the current step of the quiz and goes on to the next when it is finished. Returns 1 when
 * there is none left. */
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
