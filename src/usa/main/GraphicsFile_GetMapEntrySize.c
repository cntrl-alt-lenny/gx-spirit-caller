#include "../game/graphics_file.h"

int GraphicsFile_GetMapEntrySize(GraphicsFile *file) {
    BackgroundBlock *background = GraphicsFile_FindBlock(file, 'BGDT');

    return background != 0 ? background->entrySize : 0;
}
