#include "../game/model_resources.h"
#include "../game/runtime_math.h"
#include "../game/library_objects.h"

#define TEXPARAM_FORMAT_MASK 0x1c000000
#define TEXPARAM_FORMAT_4X4 0x14000000

/* Writes one texture's parameters into every material that names it. */
void bindMdlTex_Internal_(G3dMaterialSet *materials, G3dBindList *list, G3dTex *tex,
    G3dTexDictData *data) {
    unsigned char *numbers = (unsigned char *)materials + list->listOffset;
    unsigned int address;
    unsigned int i;

    if ((data->texImageParam & TEXPARAM_FORMAT_MASK) != TEXPARAM_FORMAT_4X4) {
        address = tex->texKey & 0xffff;
    } else {
        address = tex->tex4x4Key & 0xffff;
    }
    for (i = 0; i < list->count; i++) {
        unsigned short offset = materials->materials.entriesOffset;
        G3dDictEntries *entries = (G3dDictEntries *)((char *)&materials->materials + offset);
        char *entry = (char *)entries + entries->entrySize * numbers[i];
        unsigned int width, height;
        G3dMaterial *material =
            (G3dMaterial *)((char *)materials + *(unsigned int *)(entry + 4));

        material->texImageParam |= data->texImageParam + address;
        width = data->size & 0x7ff;
        height = (data->size >> 11) & 0x7ff;
        material->magW = width == material->width ? 0x1000 : Fx_Divide(width << 12,
            material->width << 12);
        material->magH = height == material->height ? 0x1000 : Fx_Divide(height << 12,
            material->height << 12);
    }
    list->flags |= 1;
}
