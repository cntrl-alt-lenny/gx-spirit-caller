/* SetBlackRoom(black): scenes start and end without a fade. */
#include "../game/ov000_story.h"

int Ov000_CmdSetBlackRoom(int *args) {
    SYSTEM_WORK()->noFade = args[0];
    return 1;
}
