#include "../game/ov000_story.h"

int Ov000_CmdWinWait(void) {
    return !Ov000_IsWindowMoving();
}
