/* SetNextMode(mode): which scene follows. */
#include "../game/ov000_story.h"

int Ov000_CmdSetNextMode(int *args) {
    SysWork_SetNextScene(args[0]);
    return 1;
}
