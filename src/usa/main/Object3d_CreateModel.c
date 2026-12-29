#include "../game/object3d.h"
#include <nitro/mi.h>

/* The offsets count from the start of the file. */
typedef struct ModelFile {
    char pad00[0x20];
    int materialCount, materialOffset;
    int displayListCount, displayListOffset;
    int nodeCount, nodeOffset;
    int matrixCount, matrixNodeOffset;          /* 0x38 */
    int drawIndexCount, drawIndexOffset;
    int textureCount, textureOffset;            /* 0x48 */
    int paletteCount, paletteOffset;
    int unk58, scaleShift;
} ModelFile;

extern int Object3d_CopyMaterials(void *dst, const void *src, int count);
extern int Object3d_CopyDisplayLists(DisplayList *dst, const void *src, void *fileBase, unsigned count);
extern int Object3d_CopyNodeIndices(void *dst, const void *src, int count);
extern int Object3d_CopyNodes(void *dst, const void *src, int count);
extern int Object3d_CopyDrawIndices(unsigned char *dst, const unsigned int *src,
    unsigned int count);

/* Copies the tables of a model file to memory. The display lists, pixels and colours stay in the
 * file. Returns 0 when there is no room; the Model itself is not freed then. */
Model *Object3d_CreateModel(ModelFile *file) {
    Model *model = Memory_AllocForGroup(sizeof(Model), 4, 0);

    if (model) {
        Fill32(0, model, sizeof(Model));
        model->matrixCount = file->matrixCount;
        model->textureCount = file->textureCount;
        model->paletteCount = file->paletteCount;
        model->unk2c = file->unk58;
        model->scaleShift = file->scaleShift;
        model->matrixNodes = Memory_AllocForGroup(file->matrixCount * sizeof(int), 4, 0);
        if (!model->matrixNodes) {
            goto allocation_failed;
        }
        Object3d_CopyNodeIndices(model->matrixNodes, (const char *)file + file->matrixNodeOffset,
            file->matrixCount);
        if (model->matrixCount > MATRIX_STACK_SIZE) {
            model->matrices = Memory_AllocForGroup(model->matrixCount * (2 * sizeof(Matrix43)), 4, 0);
            if (!model->matrices) {
                goto allocation_failed;
            }
        }
        model->materials = Memory_AllocForGroup(file->materialCount * sizeof(ModelMaterial), 4, 0);
        if (!model->materials) {
            goto allocation_failed;
        }
        Object3d_CopyMaterials(model->materials, (const char *)file + file->materialOffset,
            file->materialCount);
        model->nodes = Memory_AllocForGroup(file->nodeCount * sizeof(ModelNode), 4, 0);
        if (!model->nodes) {
            goto allocation_failed;
        }
        Object3d_CopyNodes(model->nodes, (const char *)file + file->nodeOffset, file->nodeCount);
        if (file->textureCount > 0) {
            model->textures = Memory_AllocForGroup(file->textureCount * sizeof(ModelTexture), 4, 0);
            if (!model->textures) {
                goto allocation_failed;
            }
            Object3d_InitTextureEntries(model->textures,
                (FileTexture *)((char *)file + file->textureOffset), (int)file,
                file->textureCount);
        }
        if (file->paletteCount > 0) {
            model->palettes = Memory_AllocForGroup(file->paletteCount * sizeof(ModelPalette), 4, 0);
            if (!model->palettes) {
                goto allocation_failed;
            }
            Object3d_InitPaletteEntries(model->palettes,
                (FilePalette *)((char *)file + file->paletteOffset), (int)file,
                file->paletteCount);
        }
        model->displayLists = Memory_AllocForGroup(file->displayListCount * sizeof(DisplayList), 4, 0);
        if (!model->displayLists) {
            goto allocation_failed;
        }
        Object3d_CopyDisplayLists(model->displayLists, (const char *)file + file->displayListOffset,
            file, file->displayListCount);
        model->drawIndices = Memory_AllocForGroup(file->drawIndexCount, 4, 0);
        if (!model->drawIndices) {
            goto allocation_failed;
        }
        Object3d_CopyDrawIndices((unsigned char *)model->drawIndices,
            (const unsigned int *)((char *)file + file->drawIndexOffset), file->drawIndexCount);
    }
    return model;
allocation_failed:
    if (model) {
        Object3d_FreeModelArrays(model);
    }
    return 0;
}
