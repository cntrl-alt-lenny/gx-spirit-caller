#include "../game/ov018_core.h"

extern int func_020a9828(void);     /* the next random number; the result is not used */

/* Runs the current step of the scene and goes on to the next when it is finished. Returns 1 when
 * there is none left. */
int Ov018_RunTitleScene(void) {
    Ov018Step step;

    func_020a9828();
    step = gOv018_TitleSteps[gSharedState.step];
    if (step != 0) {
        if (step() != 0) {
            gSharedState.step += 1;
        }
        return 0;
    }
    return 1;
}
