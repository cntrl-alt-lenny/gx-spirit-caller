/* Differs from Europe: after result 2 the European game also clears the story event's duelist and
 * its shadow duel flag. Here the story event stays as it was. */
#include "../game/scene.h"

int Scene_LeaveAcademy(void) {
    SharedState *shared = &gSharedState;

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
