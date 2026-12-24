/* The cursor starts from where it is; Ov000_DrawMenuCursor moves it. */
#include "../game/ov000_story.h"

void Ov000_MoveMenuCursor(void) {
    gOv000_Story.window.cursorStart.x = gOv000_Story.window.cursor.x;
    gOv000_Story.window.cursorStart.y = gOv000_Story.window.cursor.y;
    gOv000_Story.window.cursorTime = 255;
}
