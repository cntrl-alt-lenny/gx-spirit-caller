#include "../game/scene.h"
#include "../game/ov004_core.h"

extern const SceneStep gOv004_WirelessSceneSteps[];   /* the steps of the scene, and 0 */

/* The scene for DS wireless communications. */
int Ov004_RunWirelessScene(void) {
    SceneStep step = gOv004_WirelessSceneSteps[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step += 1;
        }
        return 0;
    }
    return 1;
}
