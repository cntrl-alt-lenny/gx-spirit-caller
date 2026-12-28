#include "../game/sprite_list.h"

struct G2dBinaryFile;
extern int NNS_G2dGetUnpackedPaletteData(struct G2dBinaryFile *container, void **out);

void *SpriteFile_LoadPalette(void **colours, char *path) {
    void *file = SpriteFile_Load(path);

    if (file != 0) {
        if (NNS_G2dGetUnpackedPaletteData(file, colours) != 0) {
            return file;
        }
        Task_InvokeLocked(file);
    }
    return 0;
}
