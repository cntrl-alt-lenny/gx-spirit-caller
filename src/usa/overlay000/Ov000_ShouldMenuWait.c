/* Do the two members differ? A menu waits as long as they do. Nothing that is known sets the second
 * one, so both stay 0. */
#include "../game/ov000_story.h"

int Ov000_ShouldMenuWait(void) {
    Story *story = &gOv000_Story;
    return story->unk04_0 != story->unk04_4;
}
