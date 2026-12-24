#include "../game/ov016_core.h"

/* Runs one step of the scene; returns 1 after the last one. The table of scenes points here. */
int Ov016_RunFriendMenuScene(void) {
    SceneStep step = gOv016_FriendMenuSteps[gOv016_SceneState.scene.step];

    if (step != 0) {
        if (step() != 0) {
            gOv016_SceneState.scene.step += 1;
            gOv016_SceneState.scene.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
