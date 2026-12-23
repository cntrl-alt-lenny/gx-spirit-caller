#include "game/ov022_core.h"

/* Runs the current step of the scene and goes on to the next when it is finished. Returns 1 when
 * there is none left. */
int Ov022_RunGameOverScene(void) {
    Ov022Step step = gOv022_GameOverSteps[data_021040ac.step];

    if (step != 0) {
        if (step() != 0) {
            data_021040ac.step += 1;
        }
        return 0;
    }
    return 1;
}
