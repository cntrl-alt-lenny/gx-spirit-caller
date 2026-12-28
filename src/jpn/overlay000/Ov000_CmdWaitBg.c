#include "../game/ov000_story.h"

int Ov000_CmdWaitBg(int *args) {
    return Ov000_IsBackgroundChanging() == 0;
}
