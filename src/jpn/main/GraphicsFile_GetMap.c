#include "../game/graphics_file.h"

void *GraphicsFile_GetMap(GraphicsFile *file) {
    BackgroundBlock *background = GraphicsFile_FindBlock(file, 'BGDT');

    return background->map;
}
