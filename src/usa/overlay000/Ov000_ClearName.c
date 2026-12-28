#include <nitro/mi.h>

#include "../game/ov000_story.h"

void Ov000_ClearName(void) {
    StoryWindow *window = &gOv000_Story_Window;
    int tiles = gOv000_Story.window.textTiles ? window->textTiles : NAME_TILES;

    MIi_CpuClearFast(0, (void *)(tiles + (int)Layer_GetTiles(LAYER_DB_BG3)),
        12 * 3 * TILE_SIZE);
}
