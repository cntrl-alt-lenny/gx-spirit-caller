#include "../game/graphics_file.h"

unsigned short *GraphicsFile_GetPalette(GraphicsFile *file) {
    PaletteBlock *palette = GraphicsFile_FindBlock(file, 'PALT');

    return palette->colours;
}
