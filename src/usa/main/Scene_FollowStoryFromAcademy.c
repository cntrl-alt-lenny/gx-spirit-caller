#include "../game/scene.h"

int Scene_FollowStoryFromAcademy(void) {
    SharedState *shared = &gSharedState;

    switch (SysWork_GetNextScene()) {
    case 1:
        if (SysWork_GetStoryEvent()->kind == 4) {
            Duel_SetUpFixedOpponent(1);
        } else {
            Duel_SetUpStory(SysWork_GetStoryEvent()->duelist, SysWork_GetStoryEvent()->kind,
                SysWork_GetStoryEvent()->value);
        }
        Scene_Push();
        shared->mode = 0x33;
        break;
    case 2:
        Scene_Reset();
        break;
    case 3:
        Scene_Push();
        shared->mode = 0xd;
        break;
    case 4:
        shared->mode = Scene_Pop() - 1;
        shared->mode = Scene_Pop() - 1;
        break;
    case 5:
        Scene_Push();
        shared->mode = 0x29;
        break;
    case 6:
        shared->mode = Scene_Pop() - 1;
        break;
    case 7:
        shared->mode = 0x23;
        break;
    case 8:
        Scene_Push();
        shared->mode = 0x21;
        break;
    case 9:
        Scene_Push();
        shared->mode = 0x2b;
        break;
    case 10:
        Scene_Push();
        shared->mode = 0xb;
        break;
    default:
    case 0:
        return 0;
    }

    SysWork_SetNextScene(0);
    return 1;
}
