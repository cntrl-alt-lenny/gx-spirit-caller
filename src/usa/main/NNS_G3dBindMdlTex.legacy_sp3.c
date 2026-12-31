#include "../game/model_resources.h"
#include "../game/library_objects.h"

/* Gives the materials of a model their textures. Returns 0 when a texture name is not in the
 * texture resource. */
int NNS_G3dBindMdlTex(G3dModel *model, G3dTex *tex) {
    G3dMaterialSet *materials = (G3dMaterialSet *)((char *)model + model->materialOffset);
    G3dDictionary *dict = (G3dDictionary *)((char *)materials + materials->texDictOffset);
    int ok = 1;
    unsigned int i;

    for (i = 0; i < dict->entryCount; i++) {
        G3dDictEntries *entries = (G3dDictEntries *)((char *)dict + dict->entriesOffset);
        G3dResName *names = (G3dResName *)((char *)entries + entries->namesOffset);
        void *data = NNS_G3dGetResDataByName(&tex->texDict, &names[i]);

        if (data != 0) {
            unsigned short offset = dict->entriesOffset;
            G3dDictEntries *lists = (G3dDictEntries *)((char *)dict + offset);
            G3dBindList *list = (G3dBindList *)(lists->data + lists->entrySize * i);

            if (!(list->flags & 1)) {
                bindMdlTex_Internal_(materials, list, tex, data);
            }
        } else {
            ok = 0;
        }
    }
    return ok;
}
