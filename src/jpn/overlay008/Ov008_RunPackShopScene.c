#include "../game/ov008_core.h"

/* Runs one step of the scene; returns 1 after the last one. The table of scenes points here. */
int Ov008_RunPackShopScene(void) {
    SceneStep step = gOv008_PackShopSteps[data_02103fcc.step];

    if (step != 0) {
        if (step() != 0) {
            gOv008_Shop.timer = 0;
            gOv008_Shop.busy = 0;
            data_02103fcc.step += 1;
        }
        return 0;
    }
    return 1;
}
