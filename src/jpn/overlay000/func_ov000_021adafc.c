/* Differs from Europe: 28 columns of tiles are cleared. Europe clears 32, because a centred text is
 * 32 columns wide there. */
#include <nitro/mi.h>

#include "../game/ov000_story.h"

void Ov000_ClearText(void) {
    StoryWindow *window = &gOv000_Story_Window;
    int tiles = gOv000_Story.window.textTiles ? window->textTiles : TEXT_TILES;

    MIi_CpuClearFast(0, (void *)(tiles + (int)Layer_GetTiles(LAYER_DB_BG3)),
        28 * 6 * TILE_SIZE);
}
