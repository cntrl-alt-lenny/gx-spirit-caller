/* Closes the window, with its texts gone at once. */
#include <nitro/mi.h>

#include "../game/ov000_story.h"

void Ov000_HideWindow(void) {
    gOv000_Story.window.phase = WINDOW_BAR_CLOSES;
    Ov000_ClearName();
    Ov000_ClearText();
    gOv000_Story.window.textState.rest = 0;
    MIi_CpuClearFast(0, (u16 *)Layer_GetMap(LAYER_DB_BG3) + MAP_AT(0, 18),
        6 * MAP_COLUMNS * sizeof(u16));
    Ov000_SetWindowOpen(0);
}
