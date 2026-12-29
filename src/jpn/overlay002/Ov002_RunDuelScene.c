#include "../game/ov002_steps.h"
#include "../game/ov002_view.h"

int Ov002_RunDuelScene(void) {
    Ov002Step step = gOv002_DuelSceneSteps[gOv002_DuelScene.index];

    if (step != 0) {
        if (step() != 0) {
            gOv002_DuelScene.index++;
            gOv002_DuelScene.stepFrame = 0;
        }
        return 0;
    }
    return 1;
}
