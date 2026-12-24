#include "../game/ov000_story.h"

int Ov000_CmdWaitBg(void) {
    return Ov000_IsBackgroundChanging() == 0;
}
