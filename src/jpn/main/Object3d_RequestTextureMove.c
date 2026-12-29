#include "../game/object_model.h"
#include "../game/scene2d.h"
#include "../game/object3d.h"

/* Asks Object3d_MovePendingTexture to load a texture at another address. Mode 1 only moves it down,
 * mode 2 only up. */
int Object3d_RequestTextureMove(Object3d *object, int index, u32 address, int mode) {
    u32 current = object->model.textures[index].address;

    if (current == address) {
        return 1;
    }
    if (mode == 1) {
        if (current < address) {
            return 1;
        }
    } else if (mode == 2) {
        if (current > address) {
            return 1;
        }
    }
    object->newTextureAddress = address;
    object->movedTexture = index;
    object->textureMovePending = 1;
    gSharedState.vramMovesPending = 1;
    return 1;
}
