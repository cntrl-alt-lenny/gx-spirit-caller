#include "../game/ov000_story.h"

int Ov000_CmdWinWait(int *args) {
    return !Ov000_IsWindowMoving();
}
