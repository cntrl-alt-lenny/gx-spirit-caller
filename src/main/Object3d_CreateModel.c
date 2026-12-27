/* Build a model from file-relative tables. Release all earlier allocations on failure. */
#include <nitro/mi.h>

typedef struct {
    int v, hi;
} E8;

typedef struct {
    int format;
    short width;
    short height;
    int pixelOffset;
    int wc;
    int unk10;
    int w14;
    int w18;
    int w1c;
} FileTexture;

typedef struct {
    char format;
    char pad3[3];
    short width;
    short height;
    int pixels;
    int wc;
    int unk10;
    int w14;
    int address;
    int extra;
} Texture;

typedef struct {
    int offset;
    int size;
} FilePalette;

typedef struct {
    int data;
    int size;
    int address;
} Palette;

typedef struct {
    void *materials, *pairs, *nodes, *indices, *matrices, *bytes;
    Texture *textures;
    Palette *palettes;
} ModelTables;

typedef struct {
    void *materials, *pairs, *nodes, *indices, *matrices, *bytes;
    Texture *textures;
    Palette *palettes;
    int indexCount, textureCount, paletteCount, unk2c, shift;
} Model;

typedef struct {
    char pad[0x20];
    int materialCount, materialOffset;
    int pairCount, pairOffset;
    int nodeCount, nodeOffset;
    int indexCount, indexOffset;
    int byteCount, byteOffset;
    int textureCount, textureOffset;
    int paletteCount, paletteOffset;
    int unk58, shift;
} Source;

extern void *Task_PostLocked(int size, int alignment, int group);
extern int Object3d_FreeModelArrays(ModelTables *model);
extern int Object3d_CopyMaterials(int dst, int src, int count);
extern int Object3d_CopyDisplayLists(E8 *dst, int src, int fileBase, unsigned count);
extern int Object3d_CopyNodeIndices(int dst, int src, int count);
extern int Object3d_CopyNodes(int dst, int src, int count);
extern int Object3d_InitTextureEntries(Texture *dst, FileTexture *src, int base,
        unsigned int count);
extern int Object3d_InitPaletteEntries(Palette *dest, FilePalette *src, int base, unsigned int count);
extern int Object3d_CopyDrawIndices(unsigned char *dst, const unsigned int *src,
        unsigned int count);

Model *Object3d_CreateModel(Source *file) {
    Model *model = Task_PostLocked(sizeof(Model), 4, 0);

    if (model) {
        Fill32(0, model, sizeof(Model));
        model->indexCount = file->indexCount;
        model->textureCount = file->textureCount;
        model->paletteCount = file->paletteCount;
        model->unk2c = file->unk58;
        model->shift = file->shift;
        model->indices = Task_PostLocked((file->indexCount * 4), 4, 0);
        if (!model->indices) {
            goto allocation_failed;
        }
        Object3d_CopyNodeIndices((int)model->indices, (int)file + file->indexOffset, file->indexCount);
        if (model->indexCount > 31) {
            model->matrices = Task_PostLocked((model->indexCount * 0x60), 4, 0);
            if (!model->matrices) {
                goto allocation_failed;
            }
        }
        model->materials = Task_PostLocked((file->materialCount * 0x58), 4, 0);
        if (!model->materials) {
            goto allocation_failed;
        }
        Object3d_CopyMaterials((int)model->materials, (int)file + file->materialOffset, file->materialCount);
        model->nodes = Task_PostLocked((file->nodeCount * 0x68), 4, 0);
        if (!model->nodes) {
            goto allocation_failed;
        }
        Object3d_CopyNodes((int)model->nodes, (int)file + file->nodeOffset, file->nodeCount);
        if (file->textureCount > 0) {
            model->textures = Task_PostLocked((file->textureCount * 0x20), 4, 0);
            if (!model->textures) {
                goto allocation_failed;
            }
            Object3d_InitTextureEntries(model->textures, (FileTexture *)((char *)file + file->textureOffset),
                (int)file,
                file->textureCount);
        }
        if (file->paletteCount > 0) {
            model->palettes = Task_PostLocked((file->paletteCount * 0xc), 4, 0);
            if (!model->palettes) {
                goto allocation_failed;
            }
            Object3d_InitPaletteEntries(model->palettes, (FilePalette *)((char *)file + file->paletteOffset),
                (int)file,
                file->paletteCount);
        }
        model->pairs = Task_PostLocked((file->pairCount * 8), 4, 0);
        if (!model->pairs) {
            goto allocation_failed;
        }
        Object3d_CopyDisplayLists(model->pairs, (int)file + file->pairOffset, (int)file, file->pairCount);
        model->bytes = Task_PostLocked(file->byteCount, 4, 0);
        if (!model->bytes) {
            goto allocation_failed;
        }
        Object3d_CopyDrawIndices(model->bytes, (const unsigned int *)((char *)file + file->byteOffset),
            file->byteCount);
    }
    return model;
allocation_failed:
    if (model) {
        Object3d_FreeModelArrays((ModelTables *)model);
    }
    return 0;
}
