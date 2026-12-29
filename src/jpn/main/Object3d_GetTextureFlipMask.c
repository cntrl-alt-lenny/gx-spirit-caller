#include "../game/object_model.h"

int Object3d_GetTextureFlipMask(int sMode, int tMode) {
    if (sMode == 2) {
        if (tMode == 2) {
            return 3;
        }
        return 1;
    }
    if (tMode == 2) {
        return 2;
    }
    return 0;
}
