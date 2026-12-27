#include "../game/graphics_file.h"

void *GraphicsFile_GetPalette(GraphicsFile *file) {
    PaletteBlock *palette = GraphicsFile_FindBlock(file, 'PALT');

    return palette->colours;
}
