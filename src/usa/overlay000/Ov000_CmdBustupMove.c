/* BustupMove(portrait, x, y, frames) */
#include "../game/ov000_story.h"

int Ov000_CmdBustupMove(int *args) {
    Ov000_MovePortrait(&gOv000_Portraits[args[0]], FX(args[1]), FX(args[2]), args[3]);
    return 1;
}
