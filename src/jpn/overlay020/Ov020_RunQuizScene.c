#include "../game/ov020_core.h"

typedef struct {
    char pad000[0xb6c];
    int step;
} SceneWork;

extern SceneWork data_02103fcc;

/* Runs the current step of the quiz and goes on to the next when it is finished. Returns 1 when
 * there is none left. */
int Ov020_RunQuizScene(void) {
    Ov020Step step = gOv020_QuizSteps[data_02103fcc.step];

    if (step != 0) {
        if (step() != 0) {
            data_02103fcc.step += 1;
        }
        return 0;
    }
    return 1;
}
