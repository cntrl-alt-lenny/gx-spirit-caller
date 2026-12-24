#include "../game/ov000_story.h"

void Ov000_SetMenuChoice(u32 choice) {
    gOv000_Story.window.choice = choice;
    gOv000_Story.window.cursorTime = 1;     /* the cursor moves all the way in this frame */
    Ov000_DrawMenuCursor(gOv000_Story.window.choice);
}
