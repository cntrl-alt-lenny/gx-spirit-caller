#include "../game/ov000_story.h"

int Ov000_IsWindowMoving(void) {
    StoryWindow *window = &data_ov000_021c74e4;
    return gOv000_Story.window.phase != WINDOW_CLOSED && window->phase != WINDOW_OPEN;
}
