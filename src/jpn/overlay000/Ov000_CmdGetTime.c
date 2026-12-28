/* GetTime(): the part of the day, 0 to 2. */
#include "../game/ov000_story.h"

int Ov000_CmdGetTime(int *args) {
    return SysWork_GetPartOfDay();
}
