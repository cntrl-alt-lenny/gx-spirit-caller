#include "game/scene.h"

/* After the map or the room: lets the story go first, else starts the scene that the result and
 * choice ask for (result 23 goes back to the scene before). Returns 1 when the story took over
 * or the result asks for nothing. */
int Scene_LeaveMapOrRoom(void) {
    SharedState *shared = &gSharedState;

    if (Scene_FollowStoryFromMapOrRoom() != 0) {
        return 1;
    }
    switch (gSharedState.result) {
    case 1:
        Scene_Push();
        shared->mode = SCENE_MODE_MAP - 1;
        break;
    case 2:
        switch (gSharedState.choice) {
        case 1:
            Scene_Push();
            shared->mode = SCENE_MODE_DECK_EDIT - 1;
            break;
        case 2:
            Scene_Push();
            shared->mode = SCENE_MODE_RECIPE_VIEW - 1;
            break;
        case 3:
            Scene_Push();
            shared->mode = SCENE_MODE_CARD_LIST - 1;
            break;
        case 4:
            Scene_Push();
            shared->mode = SCENE_MODE_LIMIT_LIST - 1;
            break;
        }
        break;
    case 3:
        Scene_Push();
        shared->mode = SCENE_MODE_CLOSET - 1;
        break;
    case 5:
        switch (gSharedState.choice) {
        case 1:
            Scene_Push();
            shared->mode = SCENE_MODE_DUELIST_LIST - 1;
            break;
        case 2:
            Scene_Push();
            shared->mode = SCENE_MODE_MAIL - 1;
            break;
        }
        break;
    case 6:
        switch (gSharedState.choice) {
        case 1:
            Scene_Push();
            shared->mode = SCENE_MODE_WIRELESS - 1;
            break;
        case 2:
            Scene_Push();
            shared->mode = SCENE_MODE_WIFI - 1;
            break;
        case 3:
            Scene_Push();
            shared->mode = SCENE_MODE_FRIEND_MENU - 1;
            break;
        case 4:
            Scene_Push();
            shared->mode = SCENE_MODE_WIFI_SETTINGS - 1;
            break;
        }
        break;
    case 21:
        Scene_Push();
        shared->mode = SCENE_MODE_ACADEMY - 1;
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
