/* Release the allocated model tables, including those filled before a load failed. */
extern void Task_InvokeLocked(void *block);

typedef struct {
    void *materials, *pairs, *nodes, *indices, *matrices, *bytes, *textures, *palettes;
} ModelTables;

int Object3d_FreeModelArrays(ModelTables *model) {
    if (!model) {
        return 0;
    }
    if (model->materials) {
        Task_InvokeLocked(model->materials);
    }
    if (model->pairs) {
        Task_InvokeLocked(model->pairs);
    }
    if (model->nodes) {
        Task_InvokeLocked(model->nodes);
    }
    if (model->indices) {
        Task_InvokeLocked(model->indices);
    }
    if (model->matrices) {
        Task_InvokeLocked(model->matrices);
    }
    if (model->bytes) {
        Task_InvokeLocked(model->bytes);
    }
    if (model->textures) {
        Task_InvokeLocked(model->textures);
    }
    if (model->palettes) {
        Task_InvokeLocked(model->palettes);
    }
    return 1;
}
