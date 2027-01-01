#include "game/system_calls.h"
#include "game/scene.h"

void Scene_LeaveTitle(void) {
    SharedState *shared = &gSharedState;

    SysWork_ClearStoryEvent();
    switch (shared->result) {
    case 0:
        Scene_Reset();
        break;
    case 1:
        if (Scene_ResumeSaved() == 0) {
            shared->mode = SCENE_MODE_ROOM - 1;
        }
        break;
    case 2:
        Scene_StartNewGame();
        break;
    }
}
