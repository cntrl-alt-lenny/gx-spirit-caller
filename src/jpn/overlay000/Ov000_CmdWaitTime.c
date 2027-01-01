/* WaitTime(frames) */
#include "../game/ov000_story.h"

int Ov000_CmdWaitTime(int *args) {
    gOv000_Script_StateBase.state.waitTime = args[0];
    return 1;
}
