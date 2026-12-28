/* Release the model buffers and each attached list. */
#include "../game/object3d.h"

extern void Task_InvokeLocked(void *block);
extern int Object3d_FreeNodeAnimation(void *block);
extern int Object3d_FreeColourTracks(ColourTracks *group);
extern int Object3d_FreeMatrixTracks(MatrixTracks *group);
extern int Object3d_FreeTextureTracks(TextureTracks *list);
extern int Object3d_FreeVisibilityTracks(VisibilityTracks *list);
extern int Object3d_FreeColourStates(void *block);
extern int Object3d_FreeMatrixStates(void *block);
extern int Object3d_FreeTextureStates(void *block);
extern int Object3d_FreeVisibilityStates(void *block);

int Object3d_FreeResources(Object3d *object) {
    if (!object) {
        return 0;
    }
    if (object->paletteBackup) {
        Task_InvokeLocked(object->paletteBackup);
    }
    if (object->textureMatrices) {
        Task_InvokeLocked(object->textureMatrices);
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
