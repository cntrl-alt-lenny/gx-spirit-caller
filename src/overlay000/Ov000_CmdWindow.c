/* Window(hidden): shows the window for texts, or hides it. */
#include "game/ov000_story.h"

int Ov000_CmdWindow(int *args) {
    if (args[0] == 0) {
        if (Ov000_GetWindowStyle()) {
            Ov000_SetWindowStyle(WINDOW_NAMED);
            Ov000_LoadWindowFrame(0);
        }
        if (Ov000_IsWindowOpen() == 0) {
            Ov000_OpenWindow();
            Ov000_ShowWindow();
        }
    } else if (Ov000_IsWindowOpen()) {
        Ov000_HideWindow();
    }
    return 1;
}
