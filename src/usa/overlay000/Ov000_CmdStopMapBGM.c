/* StopMapBGM(): the next scene does not start its music. */
#include "../game/ov000_story.h"

int Ov000_CmdStopMapBGM(void) {
    SYSTEM_WORK()->keepMusic = 3;
    return 1;
}
