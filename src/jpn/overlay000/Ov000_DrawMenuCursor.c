/* Moves the cursor of the menu towards a choice, ending slowly, and draws it. */
#include "../game/ov000_story.h"

void Ov000_DrawMenuCursor(u32 choice) {
    const MenuLine *lines = gOv000_MenuLayouts[gOv000_Story.window.size].choices;
    StoryWindow *window = &data_ov000_021c74e4;

    if (gOv000_Story.window.cursorTime) {
        if (window->cursorTime < 16) {
            window->cursorTime = 0;
        } else {
            window->cursorTime -= 16;
        }
        {
            int angle = ((255 - (int)window->cursorTime) << 14) / 255;
            s64 sine = SINE(angle);
            window->cursor.x = window->cursorStart.x
                + (int)((((lines[choice - 1].x << 12) - window->cursorStart.x) * sine + 0x800)
                    >> 12);
            window->cursor.y = window->cursorStart.y
                + (int)((sine * (((lines[choice - 1].y - 1) << 12) - window->cursorStart.y) + 0x800)
                    >> 12);
        }
    }
    Ov000_AddCursorSprite(window->confirmed, -1, 1, 16, &window->cursor, 1);
}
