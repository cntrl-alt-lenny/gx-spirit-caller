#include "game/ov010_core.h"

void Ov010_LoadSpriteBanks(void **animationFile, void **cellFile, AnimationBank **animationBank,
    CellBank **cellBank) {
    *animationFile = func_0201ed74(animationBank, gOv010_SpriteFiles[FILE_NANR]);
    *cellFile = func_0201ed3c(cellBank, gOv010_SpriteFiles[FILE_NCER]);
}
