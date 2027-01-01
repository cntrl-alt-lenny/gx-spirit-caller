/* Loads the window, or empties it when it is loaded already. */
#include <nitro/mi.h>

#include "game/ov000_story.h"

int Ov000_OpenWindow(void) {
    StoryWindow *window = &gOv000_Story_Window;

    if (!gOv000_Story.window.loaded) {
        window->load();
    } else {
        Ov000_RunWindowFree();
        MIi_CpuClearFast(0, Layer_GetTiles(LAYER_DB_BG3), TILE_SIZE);
        MIi_CpuClearFast(0, Layer_GetMap(LAYER_DB_BG3), MAP_SIZE);
    }
    window->loaded = 1;
    return 1;
}
