/* Wipe(pattern, uncovers) */
#include "../game/ov000_story.h"

int Ov000_CmdWipe(int *args) {
    if (Ov000_IsBackgroundChanging()) {
        return 0;
    }
    Ov000_StartWipe(args[0], args[1]);
    return 1;
}
