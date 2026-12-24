#include <nitro/mi.h>

#include "../game/ov000_story.h"

void Ov000_ClearName(void) {
    StoryWindow *window = &data_ov000_021c74e4;
    int tiles = gOv000_Story.window.textTiles ? window->textTiles : NAME_TILES;

    MIi_CpuClearFast(0, (void *)(tiles + (int)Layer_GetTiles(LAYER_DB_BG3)),
        12 * 3 * TILE_SIZE);
}
