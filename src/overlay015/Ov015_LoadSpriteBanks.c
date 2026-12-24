#include "game/ov015_core.h"

void Ov015_LoadSpriteBanks(void **animationFile, void **cellFile, AnimationBank **animationBank,
    CellBank **cellBank) {
    *animationFile = func_0201ed74(animationBank, gOv015_SpriteFiles[FILE_NANR]);
    *cellFile = func_0201ed3c(cellBank, gOv015_SpriteFiles[FILE_NCER]);
}
