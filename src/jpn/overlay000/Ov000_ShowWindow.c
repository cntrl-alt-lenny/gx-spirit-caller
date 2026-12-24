#include "../game/ov000_story.h"

void Ov000_ShowWindow(void) {
    gOv000_Story.window.phase = WINDOW_OPENS;
    Ov000_SetWindowOpen(1);
}
