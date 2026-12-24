/* Calls the function that should free the window, if there is one; nothing sets it. */
#include "../game/ov000_story.h"

void Ov000_RunWindowFree(void) {
    StoryWindow *window = &data_ov000_021c74e4;

    if (gOv000_Story.window.free == 0) {
        return;
    }
    window->free();
}
