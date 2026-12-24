/* SetTimeMin(time): the time of the day, in 16 steps. */
#include "../game/ov000_story.h"

int Ov000_CmdSetTimeMin(int *args) {
    SysWork_SetTimeSlot(args[0]);
    return 1;
}
