#include "game/duelist.h"
#include "game/system_calls.h"
#include "game/scene.h"

/* Two separate variables, gSceneCallback and gRandom. The original reaches gRandom from
 * gSceneCallback here; by its own name it adds a word. */
typedef struct {
    SceneDispatch dispatch;
    SceneRandom random;
} SceneStorage;

#define SCENE_RANDOM (((SceneStorage *)&gSceneCallback)->random)

/* Ticks the current scene. When it ends, the next mode starts; the modes with a case here do
 * something first, most of them go back to the scene before. The identical cases are separate in the
 * original's jump table. */
int Scene_Run(void) {
    SharedState *shared = &gSharedState;

    if (gSceneCallback.callback != 0) {
        if ((gSceneCallback.callback)() != 0) {
            switch (shared->mode) {
            case SCENE_MODE_TITLE:
                Scene_LeaveTitle();
                SCENE_RANDOM.seed = gSharedState.frame;
                SCENE_RANDOM.multiplier = 0x5d588b656c078965LL;
                SCENE_RANDOM.increment = 0x00269ec3;
                gSharedState.result = 0;
                gSharedState.choice = 0;
                gSharedState.unk044 = 0;
                gSharedState.goalDuelist = 0;
                break;
            case SCENE_MODE_ROOM:
                Scene_LeaveMapOrRoom();
                break;
            case SCENE_MODE_MAP:
                if (Scene_LeaveMapOrRoom() != 0) {
                    Scene_StartNext();
                    return 0;
                }
                break;
            case SCENE_MODE_ACADEMY:
                if (Scene_LeaveAcademy() != 0) {
                    shared->mode = Scene_Pop() - 1;
                }
                break;
            case SCENE_MODE_DECK_EDIT:
                shared->mode = Scene_Pop() - 1;
                break;
            case SCENE_MODE_DECK_TUNE:
                shared->mode = Scene_Pop() - 1;
                break;
            case SCENE_MODE_TRADE_LIST:
                shared->mode = Scene_Pop() - 1;
                break;
            case SCENE_MODE_RECIPE_VIEW:
                shared->mode = Scene_Pop() - 1;
                break;
            case SCENE_MODE_LIMIT_LIST:
                shared->mode = Scene_Pop() - 1;
                break;
            case SCENE_MODE_CARD_LIST:
                shared->mode = Scene_Pop() - 1;
                break;
            case SCENE_MODE_WIRELESS:
                shared->mode = Scene_Pop() - 1;
                break;
            case SCENE_MODE_PACK_SHOP:
                shared->mode = Scene_Pop() - 1;
                break;
            case SCENE_MODE_TUTORIAL:
                shared->mode = Scene_Pop() - 1;
                break;
            case SCENE_MODE_PUZZLE:
                shared->mode = Scene_Pop() - 1;
                break;
            case SCENE_MODE_MAIL:
                shared->mode = Scene_Pop() - 1;
                break;
            case SCENE_MODE_PASSWORD:
                shared->mode = Scene_Pop() - 1;
                break;
            case SCENE_MODE_CREDITS:
                /* The game is cleared: a title and two letters. After the save the player is at
                 * (216, 228) in area 2. */
                PlayerTitle_Unlock(33);
                SysWork_SetGameCleared(1);
                Mail_SendSpecial(7);
                Mail_SendSpecial(10);
                shared->mode = Scene_Pop() - 1;
                shared->mode = Scene_Pop() - 1;
                Duelist_SetPosition(0, FX(216), FX(228));
                SysWork_SetArea(2);
                Scene_Push();
                shared->mode = SCENE_MODE_SAVE_ON_CLEAR - 1;
                break;
            case SCENE_MODE_SAVE_ON_CLEAR:
                Scene_Reset();
                break;
            case SCENE_MODE_GAME_OVER:
                Scene_Reset();
                break;
            case SCENE_MODE_CHARA_MAKE:
                shared->mode = Scene_Pop() - 1;
                break;
            case SCENE_MODE_FRIEND_MENU:
                shared->mode = Scene_Pop() - 1;
                break;
            case SCENE_MODE_QUIZ:
                SysWork_AddShipAndRarePoints(gSharedState.result);
                shared->mode = Scene_Pop() - 1;
                break;
            case SCENE_MODE_CLOSET:
                shared->mode = Scene_Pop() - 1;
                break;
            case SCENE_MODE_DUELIST_LIST:
                shared->mode = Scene_Pop() - 1;
                break;
            case SCENE_MODE_DUEL:
                shared->mode = Scene_Pop() - 1;
                break;
            case SCENE_MODE_WIFI:
                shared->mode = Scene_Pop() - 1;
                break;
            case SCENE_MODE_WIFI_SETTINGS:
                shared->mode = Scene_Pop() - 1;
                break;
            }
            Scene_StartNext();
        }
        return 0;
    } else {
        gSceneCallback.callback = Scene_RequestByMode(shared->mode);
    }
    return 0;
}
