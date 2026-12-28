/* Release the allocated model tables, including those filled before a load failed. */
#include "../game/object3d.h"

extern void Task_InvokeLocked(void *block);

int Object3d_FreeModelArrays(Model *model) {
    if (!model) {
        return 0;
    }
    if (model->materials) {
        Task_InvokeLocked(model->materials);
    }
    if (model->displayLists) {
        Task_InvokeLocked(model->displayLists);
    }
    if (model->nodes) {
        Task_InvokeLocked(model->nodes);
    }
    if (model->matrixNodes) {
        Task_InvokeLocked(model->matrixNodes);
    }
    if (model->matrices) {
        Task_InvokeLocked(model->matrices);
    }
    if (model->drawIndices) {
        Task_InvokeLocked(model->drawIndices);
    }
    if (model->textures) {
        Task_InvokeLocked(model->textures);
    }
    if (model->palettes) {
        Task_InvokeLocked(model->palettes);
    }
    return 1;
}
