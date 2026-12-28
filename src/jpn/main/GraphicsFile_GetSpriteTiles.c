#include "../game/graphics_file.h"

char *GraphicsFile_GetSpriteTiles(GraphicsFile *file) {
    SpriteBlock *sprites = GraphicsFile_FindBlock(file, 'OBJD');

    return sprites->data + ((sprites->tableSize + 3) & ~3u);
}
