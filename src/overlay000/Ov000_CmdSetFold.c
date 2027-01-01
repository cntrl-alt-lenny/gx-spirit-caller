/* SetFold(value): with 1 the console does not go to sleep when it is closed, see Main_RunLoop. */
#include "game/power.h"
#include "game/ov000_story.h"

int Ov000_CmdSetFold(int *args) {
    Sleep_SetDisabled(args[0]);
    return 1;
}
