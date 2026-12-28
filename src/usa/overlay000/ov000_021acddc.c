/* Clears the window and chooses the functions that load it. */
#include <nitro/mi.h>

#include "../game/ov000_story.h"

void Ov000_InitWindow(void) {
    Fill32(0, &gOv000_Story_Window, sizeof(StoryWindow));
    gOv000_Story.window.loadMenu = Ov000_LoadMenuGraphics;
    gOv000_Story.window.load = Ov000_LoadWindowGraphics;
}
