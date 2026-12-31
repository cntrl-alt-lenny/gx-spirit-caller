/* Input for the menu: pen, back button and keys.
 * Differs from Europe: a choice confirmed with the pen asks for the decide sound twice, here and at
 * the end. In Europe it is asked for once. */
#include "../game/ov000_story.h"

void Ov000_ReadMenuInput(void) {
    StoryWindow *window;
    int size = gOv000_Story.window.size;
    const MenuLine *lines = gOv000_MenuLayouts[size].choices;
    int choice = gOv000_Story.window.choice;
    int count = size + 2;
    int x, y, i;

    window = &gOv000_Story_Window;
    if (Touch_IsReleased() || Touch_IsPressed()) {
        Touch_GetPoint(&x, &y);
        for (i = 0; i < count; i++) {
            if (y >= lines[i].y && y < lines[i].y + lines[i].height
                && x >= lines[i].x && x < lines[i].x + lines[i].width) {
                choice = i + 1;
                window->labelStale = 1;
                Ov000_MoveMenuCursor();
                if (Touch_IsReleased() && window->choice == (u8)choice) {
                    window->confirmed = 1;
                    PLAY_SOUND(SOUND_DECIDE);
                } else {
                    window->choice = (u8)choice;
                }
            }
        }
        if (Ov000_IsButtonChosen(window->backButton)) {
            window->choice = 0;
            window->menuTime = 255;
            window->menuPhase = MENU_PHASE_CLOSES;
            Ov000_ClearButtonChosen(window->backButton);
            PLAY_SOUND(SOUND_UNABLE);
        }
    } else {
        u32 keys = gKeys.pressed;
        if (keys & KEY_UP) {
            if (choice-- == 1) {
                choice = count;
            }
            window->labelStale = 1;
            Ov000_MoveMenuCursor();
            Ov000_PlayCursorSound();
        } else if (keys & KEY_DOWN) {
            choice++;
            if (choice == count + 1) {
                choice = 1;
            }
            window->labelStale = 1;
            Ov000_MoveMenuCursor();
            Ov000_PlayCursorSound();
        } else if (keys & KEY_A) {
            window->confirmed = 1;
        } else if (keys & KEY_B) {
            /* A menu with two choices and no way back takes B as the second one. */
            if (window->size == 0 || window->back != BACK_NONE) {
                PLAY_SOUND(SOUND_UNABLE);
                window->menuPhase = MENU_PHASE_CLOSES;
                window->menuTime = 255;
                if (window->back != BACK_NONE) {
                    choice = 0;
                } else {
                    choice = 2;
                }
            }
        }
        window->choice = (u8)choice;
    }
    if (window->confirmed) {
        PLAY_SOUND(SOUND_DECIDE);
        window->menuTime = 255;
        window->menuPhase++;
    }
}
