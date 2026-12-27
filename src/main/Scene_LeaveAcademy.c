#include "game/scene.h"

int Scene_LeaveAcademy(void) {
    SharedState *shared = &gSharedState;
    StoryRequest *event;

    if (Scene_FollowStoryFromAcademy() != 0) {
        return 0;
    }
    switch (gSharedState.result - 1) {
    case 0:
        switch (gSharedState.choice) {
        case 1:
            Scene_Push();
            shared->mode = 0x17;
            break;
        case 2:
            Scene_Push();
            shared->mode = 0x1f;
            break;
        }
        break;
    case 1:
        switch (gSharedState.choice) {
        case 1:
            Scene_Push();
            shared->mode = 0x19;
            break;
        case 2:
            Scene_Push();
            shared->mode = 0x1b;
            break;
        }
        event = SysWork_GetStoryEvent();
        event->duelist = 0;
        event = SysWork_GetStoryEvent();
        event->flags &= ~0x200;
        break;
    case 2:
        Scene_Push();
        shared->mode = 0x2b;
        break;
    case -1:
        return 1;
    }
    return 0;
}
