#include "../game/graphics_file.h"

char *GraphicsFile_GetBackgroundTiles(GraphicsFile *file) {
    BackgroundBlock *background = GraphicsFile_FindBlock(file, 'BGDT');

    return (char *)background->map + ((background->mapSize + 3) & ~3u);
}
