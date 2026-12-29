/* Does no text wait for a key? */
#include "../game/ov000_story.h"

int Ov000_IsTextWaitOver(void) {
    return gOv000_Story.window.waitsForKey == 0;
}
