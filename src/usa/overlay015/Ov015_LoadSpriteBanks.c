#include "../game/ov015_core.h"

void Ov015_LoadSpriteBanks(void **animationFile, void **cellFile, AnimationBank **animationBank,
    CellBank **cellBank) {
    *animationFile = func_0201ed20(animationBank, gOv015_SpriteFiles[FILE_NANR]);
    *cellFile = func_0201ece8(cellBank, gOv015_SpriteFiles[FILE_NCER]);
}
