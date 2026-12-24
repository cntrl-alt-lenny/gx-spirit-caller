/* StopMapWin(stop) */
#include "../game/ov000_story.h"

int Ov000_CmdStopMapWin(int *args) {
    SYSTEM_WORK()->noWindow = args[0];
    return 1;
}
