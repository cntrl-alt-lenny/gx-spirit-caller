/* Moves the cursor of the menu towards a choice, ending slowly, and draws it. */
#include "../game/ov000_story.h"

void Ov000_DrawMenuCursor(u32 choice) {
    const MenuLine *lines = gOv000_MenuLayouts[gOv000_Story.window.size].choices;
    StoryWindow *window = &gOv000_Story_Window;

    if (gOv000_Story.window.cursorTime) {
        if (window->cursorTime < 16) {
            window->cursorTime = 0;
        } else {
            window->cursorTime -= 16;
        }
        /* A quarter of a sine wave while the time goes from 255 down to 0: fast, then slow. */
        {
            int angle = ((255 - (int)window->cursorTime) << 14) / 255;
            s64 sine = SINE(angle);
            window->cursor.x = window->cursorStart.x
                + FX_MUL(FX(lines[choice - 1].x) - window->cursorStart.x, sine);
            window->cursor.y = window->cursorStart.y
                + FX_MUL(sine, FX(lines[choice - 1].y - 1) - window->cursorStart.y);
        }
    }
    Ov000_AddCursorSprite(window->confirmed, -1, 1, 16, &window->cursor, 1);
}
