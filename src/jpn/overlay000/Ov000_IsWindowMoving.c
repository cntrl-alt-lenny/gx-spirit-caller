#include "../game/ov000_story.h"

int Ov000_IsWindowMoving(void) {
    StoryWindow *window = &gOv000_Story_Window;
    return gOv000_Story.window.phase != WINDOW_CLOSED && window->phase != WINDOW_OPEN;
}
