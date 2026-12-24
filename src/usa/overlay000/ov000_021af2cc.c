/* Do letters still come, without waiting for a key? */
#include "../game/ov000_story.h"

u32 Ov000_IsTextRunning(void) {
    return gOv000_Story.window.textRuns;
}
