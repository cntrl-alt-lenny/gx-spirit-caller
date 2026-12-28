#include "../game/library_objects.h"

extern void *NNS_G3dGetResDataByName(const G3dDictionary *dict, const G3dResName *name);
extern void bindMdlTex_Internal_(G3dMaterialSet *materials, G3dBindList *list, G3dTex *tex,
    G3dTexDictData *data);

/* Gives the materials of a model their textures. Returns 0 when a texture name is not in the
 * texture resource. */
int NNS_G3dBindMdlTex(G3dModel *model, G3dTex *tex) {
    G3dMaterialSet *materials = (G3dMaterialSet *)((char *)model + model->materialOffset);
    G3dDictionary *dict = (G3dDictionary *)((char *)materials + materials->texDictOffset);
    int ok = 1;
    unsigned int i;

    for (i = 0; i < dict->entryCount; i++) {
        G3dDictEntries *entries = (G3dDictEntries *)((char *)dict + dict->entriesOffset);
        void *data = NNS_G3dGetResDataByName(&tex->texDict,
            (G3dResName *)((char *)entries + entries->namesOffset + i * sizeof(G3dResName)));

        if (data != 0) {
            unsigned short offset = dict->entriesOffset;
            unsigned short entrySize = *(unsigned short *)((char *)dict + offset);
            G3dBindList *list = (G3dBindList *)((char *)dict + offset + 4 + entrySize * i);

            if (!(list->flags & 1)) {
                bindMdlTex_Internal_(materials, list, tex, data);
            }
        } else {
            ok = 0;
        }
    }
    return ok;
}
