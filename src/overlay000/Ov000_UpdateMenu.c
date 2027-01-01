/* One frame of the menu, by its phase. */
#include "game/ov000_story.h"

void Ov000_UpdateMenu(void) {
    StoryWindow *window = &gOv000_Story_Window;
    int time;

    if (gOv000_Story.window.menuPhase >= MENU_PHASE_OPENS
        && window->menuPhase <= MENU_PHASE_CHOSEN) {
        if (window->back == BACK_BUTTON) {
            int i;
            Ov000Button *button = window->backButton;
            i = 0;
            do {
                Ov000_UpdateButton(button);
                Ov000_DrawButton(button);
                i++;
                button++;
            } while (i < (u32)BACK_BUTTONS);     /* unsigned, as in the original */
        }
        Ov000_DrawMenuCursor(window->choice);
        Ov000_UpdateLabel(&window->label);
    }

    switch (window->menuPhase) {
    case MENU_PHASE_NONE:
        break;
    case MENU_PHASE_STARTS:
        Ov000_ClearMenuWaitValue(0);
        window->menuPhase++;
        break;
    case MENU_PHASE_LOADS:
        if (Ov000_ShouldMenuWait() != 0) {
            return;
        }
        Ov000_ShowPlanes(SCREEN_MAIN, window->menuPlanes);
        Ov000_RemoveBlendPlanes(SCREEN_MAIN, PLANES_AND_BACKDROP, PLANES_AND_BACKDROP);
        Ov000_AddBlendPlanes(SCREEN_MAIN, window->menuPlanes,
            (~window->menuPlanes & 15) | PLANE_OBJ);
        Ov000_SetBlendWeights(SCREEN_MAIN, 0, 16);
        Ov000_UpdateScreens();
        Ov000_RunMenuLoader(window->size);
        Ov000_DrawMenu(window->heading, window->choices);
        window->labelStale = 1;
        if (window->heading != 0) {
            Memory_FreeBlock(window->heading);
        }
        if (window->choices != 0) {
            Memory_FreeBlock(window->choices);
        }
        window->choices = 0;
        window->heading = 0;
        window->menuPhase++;
        break;
    case MENU_PHASE_OPENS:
        time = window->menuTime + 24;
        if (time > 255) {
            window->menuPhase++;
            time = 255;
        }
        Ov000_SetBlendWeights(SCREEN_MAIN, time * 12 / 255, 16 - time * 12 / 255);
        REG_BG2OFS = 0;
        if (window->menuPlanes & PLANE_BG0) {
            REG_BG0OFS = 0;
        } else {
            REG_BG3OFS = 0;
        }
        window->menuTime = (u8)time;
        break;
    case MENU_PHASE_READY:
        Ov000_ReadMenuInput();
        break;
    case MENU_PHASE_CHOSEN:
        time = window->menuTime - 8;
        if (time <= 0) {
            time = 255;
            Ov000_RemoveBlendPlanes(SCREEN_MAIN, ALL_PLANES, ALL_PLANES);
            Ov000_AddBlendPlanes(SCREEN_MAIN, window->menuPlanes,
                (~window->menuPlanes & 15) | PLANE_OBJ);
            window->menuPhase++;
        }
        window->menuTime = time;
        break;
    case MENU_PHASE_CLOSES:
        time = window->menuTime - 24;
        if (time < 0) {
            time = 0;
            Ov000_HidePlanes(SCREEN_MAIN, window->menuPlanes);
            window->menuPhase++;
        } else {
            Ov000_SetBlendWeights(SCREEN_MAIN, time * 12 / 255, 16 - time * 12 / 255);
        }
        window->menuTime = (u8)time;
        break;
    case MENU_PHASE_CLOSED:
        if (Ov000_ShouldMenuWait() != 0) {
            return;
        }
        window->menuPhase++;
        break;
    }
}
