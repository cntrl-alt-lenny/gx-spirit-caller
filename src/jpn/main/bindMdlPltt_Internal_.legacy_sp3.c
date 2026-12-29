#include "../game/model_resources.h"
#include "../game/library_objects.h"

/* Writes one palette's address into every material that names it. */
void bindMdlPltt_Internal_(G3dMaterialSet *materials, G3dBindList *list, G3dTex *tex,
    G3dPlttDictData *data) {
    unsigned char *numbers = (unsigned char *)materials + list->listOffset;
    unsigned short key = tex->plttKey;
    unsigned short offset = data->offset;
    unsigned int i;

    if (!(data->flags & 1)) {
        offset >>= 1;
        key >>= 1;
    }
    for (i = 0; i < list->count; i++) {
        unsigned char number = numbers[i];
        unsigned short entriesOffset = materials->materials.entriesOffset;
        G3dDictEntries *entries =
            (G3dDictEntries *)((char *)&materials->materials + entriesOffset);
        char *entry = (char *)entries + entries->entrySize * number;
        G3dMaterial *material =
            (G3dMaterial *)((char *)materials + *(unsigned int *)(entry + 4));

        material->plttBase = offset + key;
    }
    list->flags |= 1;
}
