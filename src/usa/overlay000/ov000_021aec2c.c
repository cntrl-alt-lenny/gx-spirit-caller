/* A finger that points down, in the corner of the window, instead of the icon that comes only when
 * the text waits. With it the key for the next part has no sound. */
#include "../game/ov000_story.h"

void Ov000_ShowFinger(u32 shown) {
    gOv000_Story.window.fingerShown = shown;
}
