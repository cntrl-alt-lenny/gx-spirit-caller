/* MapWarp(region, x, y): puts the player there. */
#include "../game/ov000_story.h"

int Ov000_CmdMapWarp(int *args) {
    Ov011_EnterAreaAt(args[0], args[1], args[2]);
    return 1;
}
