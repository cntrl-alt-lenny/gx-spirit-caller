#include "../game/ov012_core.h"

/* Runs one step of the scene; returns 1 after the last one. The table of scenes points here. */
int Ov012_RunRoomScene(void) {
    SceneStep step = gOv012_RoomSteps[data_02103fcc.step];

    if (step != 0) {
        if (step() != 0) {
            data_02103fcc.step += 1;
        }
        return 0;
    }
    return 1;
}
