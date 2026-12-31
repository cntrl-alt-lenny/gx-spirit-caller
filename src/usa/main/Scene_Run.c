#include "../game/duelist.h"
#include "../game/system_calls.h"
#include "../game/scene.h"

/* SysWork_AddShipAndRarePoints  handles the result of mode 44 */

/* Two separate variables, gSceneCallback and gRandom. The original reaches gRandom from
 * gSceneCallback here; by its own name it adds a word. */
typedef struct {
    SceneDispatch dispatch;
    SceneRandom random;
} SceneStorage;

#define SCENE_RANDOM (((SceneStorage *)&gSceneCallback)->random)

/* Ticks the current scene. When it ends, the next mode starts; the modes with a case here do
 * something first, most of them choose another mode. The identical cases are separate in the
 * original's jump table. */
int Scene_Run(void) {
    SharedState *shared = &gSharedState;

    if (gSceneCallback.callback != 0) {
        if ((gSceneCallback.callback)() != 0) {
            switch (shared->mode) {
            case 2:
                Scene_LeaveTitle();
                SCENE_RANDOM.seed = gSharedState.frame;
                SCENE_RANDOM.multiplier = 0x5d588b656c078965LL;
                SCENE_RANDOM.increment = 0x00269ec3;
                gSharedState.result = 0;
                gSharedState.choice = 0;
                gSharedState.unk044 = 0;
                gSharedState.goalDuelist = 0;
                break;
            case 6:
                Scene_LeaveMapOrRoom();
                break;
            case 4:
                if (Scene_LeaveMapOrRoom() != 0) {
                    Scene_StartNext();
                    return 0;
                }
                break;
            case 8:
                if (Scene_LeaveAcademy() != 0) {
                    shared->mode = Scene_Pop() - 1;
                }
                break;
            case 10:
                shared->mode = Scene_Pop() - 1;
                break;
            case 12:
                shared->mode = Scene_Pop() - 1;
                break;
            case 14:
                shared->mode = Scene_Pop() - 1;
                break;
            case 16:
                shared->mode = Scene_Pop() - 1;
                break;
            case 18:
                shared->mode = Scene_Pop() - 1;
                break;
            case 20:
                shared->mode = Scene_Pop() - 1;
                break;
            case 22:
                shared->mode = Scene_Pop() - 1;
                break;
            case 24:
                shared->mode = Scene_Pop() - 1;
                break;
            case 26:
                shared->mode = Scene_Pop() - 1;
                break;
            case 28:
                shared->mode = Scene_Pop() - 1;
                break;
            case 30:
                shared->mode = Scene_Pop() - 1;
                break;
            case 32:
                shared->mode = Scene_Pop() - 1;
                break;
            case 34:
                PlayerTitle_Unlock(0x21);
                SysWork_SetGameCleared(1);
                Mail_SendSpecial(7);
                Mail_SendSpecial(10);
                shared->mode = Scene_Pop() - 1;
                shared->mode = Scene_Pop() - 1;
                Duelist_SetPosition(0, 0xd8000, 0xe4000);
                SysWork_SetArea(2);
                Scene_Push();
                shared->mode = 37;
                break;
            case 38:
                Scene_Reset();
                break;
            case 36:
                Scene_Reset();
                break;
            case 42:
                shared->mode = Scene_Pop() - 1;
                break;
            case 46:
                shared->mode = Scene_Pop() - 1;
                break;
            case 44:
                SysWork_AddShipAndRarePoints(gSharedState.result);
                shared->mode = Scene_Pop() - 1;
                break;
            case 48:
                shared->mode = Scene_Pop() - 1;
                break;
            case 50:
                shared->mode = Scene_Pop() - 1;
                break;
            case 52:
                shared->mode = Scene_Pop() - 1;
                break;
            case 54:
                shared->mode = Scene_Pop() - 1;
                break;
            case 56:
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
