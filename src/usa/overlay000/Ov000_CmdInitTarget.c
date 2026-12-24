/* InitTarget(): a function of the map, which places its people and other targets. */
#include "../game/ov000_story.h"

int Ov000_CmdInitTarget(void) {
    Ov011_PlacePeople();
    return 1;
}
