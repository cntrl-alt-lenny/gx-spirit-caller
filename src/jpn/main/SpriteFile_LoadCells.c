#include "../game/sprite_list.h"

extern int NNS_G2dGetUnpackedCellBank(void *container, struct G2dCellBank **out);

void *SpriteFile_LoadCells(CellBank **bank, char *path) {
    void *file = SpriteFile_Load(path);

    if (file != 0) {
        if (NNS_G2dGetUnpackedCellBank(file, bank) != 0) {
            return file;
        }
        Memory_FreeBlock(file);
    }
    return 0;
}
