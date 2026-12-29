#include "../game/object_model.h"

int Object3d_GetTextureRepeatMask(int sMode, int tMode) {
    if (sMode) {
        if (tMode) {
            return 3;
        }
        return 1;
    }
    if (tMode) {
        return 2;
    }
    return 0;
}
