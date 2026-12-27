#include "../game/graphics_file.h"

int GraphicsFile_GetPaletteSize(GraphicsFile *file) {
    PaletteBlock *palette = GraphicsFile_FindBlock(file, 'PALT');

    return palette != 0 ? palette->count << 1 : 0;
}
