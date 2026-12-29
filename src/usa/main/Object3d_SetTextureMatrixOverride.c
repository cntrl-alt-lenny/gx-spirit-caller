#include <nitro/mi.h>

#include "../game/object3d.h"

int Object3d_SetTextureMatrixOverride(Object3d *object, int index, Matrix44 *matrix) {
    if (object->textureMatrices == 0) {
        object->textureMatrices = Memory_AllocForGroup(0x80, 4, 0);
        Fill32(0, object->textureMatrices, 0x80);
    }
    object->textureMatrices[index] = matrix;
    return 1;
}
