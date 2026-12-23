#include "../game/ov013_core.h"

/* Runs one step of the scene; returns 1 after the last one. The table of scenes points here. */
int Ov013_RunAcademyScene(void) {
    SceneStep step = gOv013_AcademySteps[data_02103fcc.step];

    if (step != 0) {
        if (step() != 0) {
            data_02103fcc.step += 1;
        }
        return 0;
    }
    return 1;
}
