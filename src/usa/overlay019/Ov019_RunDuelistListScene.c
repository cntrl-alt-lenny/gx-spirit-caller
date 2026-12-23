#include "../game/ov019_core.h"

/* Runs one step of the scene; returns 1 after the last one. The table of scenes points here. */
int Ov019_RunDuelistListScene(void) {
    SceneStep step = gOv019_DuelistListSteps[gOv019_SceneState.step];

    if (step != 0) {
        if (step() != 0) {
            gOv019_SceneState.step += 1;
            gOv019_SceneState.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
