#include "../game/ov000_story.h"

int Ov000_CmdWaitText(void) {
    return Ov000_IsTextDone() != 0;
}
