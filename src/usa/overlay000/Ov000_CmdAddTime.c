/* AddTime(time) */
#include "../game/ov000_story.h"

int Ov000_CmdAddTime(int *args) {
    SysWork_AddTime(args[0]);
    return 1;
}
