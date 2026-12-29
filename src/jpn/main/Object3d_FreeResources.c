/* Release the model buffers and each attached list. */
#include "../game/object_animation.h"
#include "../game/object_model.h"
#include "../game/object3d.h"

int Object3d_FreeResources(Object3d *object) {
    if (!object) {
        return 0;
    }
    if (object->paletteBackup) {
        Memory_FreeBlock(object->paletteBackup);
    }
    if (object->textureMatrices) {
        Memory_FreeBlock(object->textureMatrices);
    }
    Object3d_FreeModelArrays(&object->model);
    Object3d_FreeNodeAnimation(object->nodeAnimation);
    Object3d_FreeColourTracks(object->colourTracks);
    Object3d_FreeMatrixTracks(object->matrixTracks);
    Object3d_FreeTextureTracks(object->textureTracks);
    Object3d_FreeVisibilityTracks(object->visibilityTracks);
    Object3d_FreeColourStates(object->colourStates);
    Object3d_FreeMatrixStates(object->matrixStates);
    Object3d_FreeTextureStates(object->textureStates);
    Object3d_FreeVisibilityStates(object->visibilityStates);
    return 1;
}
