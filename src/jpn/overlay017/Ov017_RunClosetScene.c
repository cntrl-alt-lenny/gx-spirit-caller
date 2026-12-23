#include "../game/ov017_core.h"

/* Runs one step of the scene; returns 1 after the last one. The table of scenes points here. */
int Ov017_RunClosetScene(void) {
    SceneStep step = gOv017_ClosetSteps[gOv017_SceneState.step];

    if (step != 0) {
        if (step() != 0) {
            gOv017_SceneState.step += 1;
            gOv017_SceneState.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
