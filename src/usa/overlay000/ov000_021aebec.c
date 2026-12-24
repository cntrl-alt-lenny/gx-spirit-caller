/* Does no text wait for a key? */
#include "../game/ov000_story.h"

int Ov000_IsTextDone(void) {
    return gOv000_Story.window.waitsForKey == 0;
}
