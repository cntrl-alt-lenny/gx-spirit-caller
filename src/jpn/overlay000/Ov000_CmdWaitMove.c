/* WaitMove(portrait) */
#include "../game/ov000_story.h"

int Ov000_CmdWaitMove(int *args) {
    return Ov000_IsPortraitMoving(&gOv000_Portraits[args[0]]) == 0;
}
