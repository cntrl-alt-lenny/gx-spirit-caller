/* Release the allocated model tables, including those filled before a load failed. */
#include "../game/object3d.h"

extern void Memory_FreeBlock(void *block);

int Object3d_FreeModelArrays(Model *model) {
    if (!model) {
        return 0;
    }
    if (model->materials) {
        Memory_FreeBlock(model->materials);
    }
    if (model->displayLists) {
        Memory_FreeBlock(model->displayLists);
    }
    if (model->nodes) {
        Memory_FreeBlock(model->nodes);
    }
    if (model->matrixNodes) {
        Memory_FreeBlock(model->matrixNodes);
    }
    if (model->matrices) {
        Memory_FreeBlock(model->matrices);
    }
    if (model->drawIndices) {
        Memory_FreeBlock(model->drawIndices);
    }
    if (model->textures) {
        Memory_FreeBlock(model->textures);
    }
    if (model->palettes) {
        Memory_FreeBlock(model->palettes);
    }
    return 1;
}
