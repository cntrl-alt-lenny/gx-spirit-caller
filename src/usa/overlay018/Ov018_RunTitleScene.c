#include "../game/runtime_state.h"
#include "../game/ov018_core.h"

/* rand  the next random number; the result is not used */

/* Runs the current step of the scene and goes on to the next when it is finished. Returns 1 when
 * there is none left. */
int Ov018_RunTitleScene(void) {
    Ov018Step step;

    rand();
    step = gOv018_TitleSteps[gSharedState.step];
    if (step != 0) {
        if (step() != 0) {
            gSharedState.step += 1;
        }
        return 0;
    }
    return 1;
}
