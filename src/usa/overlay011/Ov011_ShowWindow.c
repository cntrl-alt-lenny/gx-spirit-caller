#include "../game/ov011_core.h"

/* Shows the window for texts, unless a script has forbidden it. */
void Ov011_ShowWindow(void) {
    if (SYSTEM_WORK()->noWindow) {
        return;
    }
    Ov000_ShowWindow();
}

/* Hides the window for texts, unless a script has forbidden it. */
void Ov011_HideWindow(void) {
    if (SYSTEM_WORK()->noWindow) {
        return;
    }
    Ov000_HideWindow();
}

/* Tells the window whether it is forbidden, and sets it up again. */
void Ov011_ResetWindow(void) {
    gOv000_Story_Window.startsClosed = SYSTEM_WORK()->noWindow;
    Ov000_OpenWindow();
}
