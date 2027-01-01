/* BustupSet(portrait, person) */
#include "game/ov000_story.h"

int Ov000_CmdBustupSet(int *args) {
    Ov000_LoadPortrait(&gOv000_Portraits[args[0]], args[1], EXTENDED_PALETTE_SIZE);
    return 1;
}
