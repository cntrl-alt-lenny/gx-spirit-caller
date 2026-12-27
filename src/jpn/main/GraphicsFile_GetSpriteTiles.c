#include "../game/graphics_file.h"

void *GraphicsFile_GetSpriteTiles(GraphicsFile *file) {
    SpriteBlock *sprites = GraphicsFile_FindBlock(file, 'OBJD');

    return sprites->data + ((sprites->tableSize + 3) & ~3u);
}
