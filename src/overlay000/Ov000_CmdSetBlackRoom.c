/* SetBlackRoom(black): scenes start and end without a fade. */
#include "game/ov000_story.h"

int Ov000_CmdSetBlackRoom(int *args) {
    GetSystemWork()->noFade = args[0];
    return 1;
}
