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
            shared->mode = SCENE_MODE_PACK_SHOP - 1;
            break;
        case 2:
            Scene_Push();
            shared->mode = SCENE_MODE_PASSWORD - 1;
            break;
        }
        break;
    case 1:
        switch (gSharedState.choice) {
        case 1:
            Scene_Push();
            shared->mode = SCENE_MODE_TUTORIAL - 1;
            break;
        case 2:
            Scene_Push();
            shared->mode = SCENE_MODE_PUZZLE - 1;
            break;
        }
        event = SysWork_GetStoryEvent();
        event->duelist = 0;
        event = SysWork_GetStoryEvent();
        event->flags &= ~STORY_SHADOW_DUEL;
        break;
    case 2:
        Scene_Push();
        shared->mode = SCENE_MODE_QUIZ - 1;
        break;
    case -1:
        return 1;
    }
    return 0;
}
