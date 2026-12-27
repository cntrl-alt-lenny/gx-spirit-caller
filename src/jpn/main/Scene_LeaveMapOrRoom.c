#include "../game/scene.h"

int Scene_LeaveMapOrRoom(void) {
    SharedState *shared = &gSharedState;

    if (Scene_FollowStoryFromMapOrRoom() != 0) {
        return 1;
    }

    switch (gSharedState.result) {
    case 1:
        Scene_Push();
        shared->mode = 3;
        break;
    case 2:
        switch (gSharedState.choice) {
        case 1:
            Scene_Push();
            shared->mode = 9;
            break;
        case 2:
            Scene_Push();
            shared->mode = 0xf;
            break;
        case 3:
            Scene_Push();
            shared->mode = 0x13;
            break;
        case 4:
            Scene_Push();
            shared->mode = 0x11;
            break;
        }
        break;
    case 3:
        Scene_Push();
        shared->mode = 0x2f;
        break;
    case 5:
        switch (gSharedState.choice) {
        case 1:
            Scene_Push();
            shared->mode = 0x31;
            break;
        case 2:
            Scene_Push();
            shared->mode = 0x1d;
            break;
        }
        break;
    case 6:
        switch (gSharedState.choice) {
        case 1:
            Scene_Push();
            shared->mode = 0x15;
            break;
        case 2:
            Scene_Push();
            shared->mode = 0x35;
            break;
        case 3:
            Scene_Push();
            shared->mode = 0x2d;
            break;
        case 4:
            Scene_Push();
            shared->mode = 0x37;
            break;
        }
        break;
    case 21:
        Scene_Push();
        shared->mode = 7;
        gSharedState.result = 0;
        break;
    case 23:
        gSharedState.result = 1;
        shared->mode = Scene_Pop() - 1;
        break;
    case 4:
        break;
    case 0:
    default:
        return 1;
    }
    return 0;
}
