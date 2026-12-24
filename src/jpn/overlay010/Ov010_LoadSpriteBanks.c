#include "../game/ov010_core.h"

void Ov010_LoadSpriteBanks(void **animationFile, void **cellFile, AnimationBank **animationBank,
    CellBank **cellBank) {
    *animationFile = SpriteFile_LoadAnimations(animationBank, gOv010_SpriteFiles[FILE_NANR]);
    *cellFile = SpriteFile_LoadCells(cellBank, gOv010_SpriteFiles[FILE_NCER]);
}
