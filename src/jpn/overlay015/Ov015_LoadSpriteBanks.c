#include "../game/ov015_core.h"

void Ov015_LoadSpriteBanks(void **animationFile, void **cellFile, AnimationBank **animationBank,
    CellBank **cellBank) {
    *animationFile = SpriteFile_LoadAnimations(animationBank, gOv015_SpriteFiles[FILE_NANR]);
    *cellFile = SpriteFile_LoadCells(cellBank, gOv015_SpriteFiles[FILE_NCER]);
}
