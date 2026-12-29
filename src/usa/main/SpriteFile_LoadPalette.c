#include "../game/cell_animation.h"
#include "../game/sprite_list.h"

struct G2dBinaryFile;

void *SpriteFile_LoadPalette(void **colours, char *path) {
    void *file = SpriteFile_Load(path);

    if (file != 0) {
        if (NNS_G2dGetUnpackedPaletteData(file, colours) != 0) {
            return file;
        }
        Memory_FreeBlock(file);
    }
    return 0;
}
