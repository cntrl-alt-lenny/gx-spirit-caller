#include "game/scene.h"

/* Chooses the scene that the story asked for with SysWork_SetNextScene. Returns 0 if it asked for
 * none. */
int Scene_FollowStoryFromMapOrRoom(void) {
    SharedState *shared = &gSharedState;

    switch (SysWork_GetNextScene()) {
    case NEXT_SCENE_DUEL:
        if (SysWork_GetStoryEvent()->kind == 4) {
            Duel_SetUpFixedOpponent(1);
        } else {
            Duel_SetUpStory(SysWork_GetStoryEvent()->duelist, SysWork_GetStoryEvent()->kind,
                            SysWork_GetStoryEvent()->value);
        }
        Scene_Push();
        shared->mode = SCENE_MODE_DUEL - 1;
        break;
    case NEXT_SCENE_RESET:
        Scene_Reset();
        break;
    case NEXT_SCENE_TRADE_LIST:
        Scene_Push();
        shared->mode = SCENE_MODE_TRADE_LIST - 1;
        break;
    case NEXT_SCENE_ROOM:
        shared->mode = Scene_Pop() - 1;
        break;
    case NEXT_SCENE_CHARA_MAKE:
        Scene_Push();
        shared->mode = SCENE_MODE_CHARA_MAKE - 1;
        break;
    case NEXT_SCENE_MAP:
        Scene_Push();
        shared->mode = SCENE_MODE_MAP - 1;
        break;
    case NEXT_SCENE_GAME_OVER:
        shared->mode = SCENE_MODE_GAME_OVER - 1;
        break;
    case NEXT_SCENE_CREDITS:
        Scene_Push();
        shared->mode = SCENE_MODE_CREDITS - 1;
        break;
    case NEXT_SCENE_QUIZ:
        Scene_Push();
        shared->mode = SCENE_MODE_QUIZ - 1;
        break;
    case NEXT_SCENE_DECK_TUNE:
        Scene_Push();
        shared->mode = SCENE_MODE_DECK_TUNE - 1;
        break;
    default:
        return 0;
    }
    SysWork_SetNextScene(NEXT_SCENE_NONE);
    return 1;
}
