/* Sets a member of the story that Ov000_ShouldMenuWait compares with its neighbour. It has four bits
 * and the value is shifted by twelve, so it is always 0. */
#include "../game/ov000_story.h"

void Ov000_ClearMenuWaitValue(int value) {
    gOv000_Story.unk04_0 = value << 12;
}
