/* WaitTime(frames) */
#include "game/ov000_story.h"

int Ov000_CmdWaitTime(int *args) {
    data_ov000_021c8c8c.state.waitTime = args[0];
    return 1;
}
