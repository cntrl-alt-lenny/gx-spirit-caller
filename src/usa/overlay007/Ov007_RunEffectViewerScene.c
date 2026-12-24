#include "../game/ov007_core.h"

/* Runs one step each frame; 1 after the last one. */
int Ov007_RunEffectViewerScene(void) {
    SceneStep step = gOv007_EffectViewerSteps[gOv007_SceneState.step];

    if (step != 0) {
        if (step() != 0) {
            gOv007_SceneState.step += 1;
            gOv007_SceneState.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
