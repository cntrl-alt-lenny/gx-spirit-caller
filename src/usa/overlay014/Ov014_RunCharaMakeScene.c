#include "../game/ov014_core.h"

/* Runs one step of the scene; returns 1 after the last one. The table of scenes points here. */
int Ov014_RunCharaMakeScene(void) {
    SceneStep step = gOv014_CharaMakeSteps[gOv014_Scene.step];

    if (step != 0) {
        if (step() != 0) {
            gOv014_Scene.step += 1;
            gOv014_Scene.unk04 = 0;
        }
        return 0;
    }
    return 1;
}
