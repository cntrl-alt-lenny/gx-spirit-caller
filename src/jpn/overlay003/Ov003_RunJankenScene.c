#include "../game/ov003_core.h"

/* Runs one step each frame; 1 after the last one. */
int Ov003_RunJankenScene(void) {
    SceneStep step = gOv003_JankenSteps[gOv003_SceneState.scene.step];

    if (step != 0) {
        if (step() != 0) {
            gOv003_SceneState.scene.step++;
            gOv003_SceneState.scene.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
