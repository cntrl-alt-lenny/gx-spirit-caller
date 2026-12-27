#include "../game/scene.h"

extern void SysWork_ClearField0x810(void);

void Scene_LeaveTitle(void) {
    SharedState *shared = &gSharedState;

    SysWork_ClearField0x810();
    switch (shared->result) {
    case 0:
        Scene_Reset();
        break;
    case 1:
        if (Scene_ResumeSaved() == 0) {
            shared->mode = 5;
        }
        break;
    case 2:
        Scene_StartNewGame();
        break;
    }
}
