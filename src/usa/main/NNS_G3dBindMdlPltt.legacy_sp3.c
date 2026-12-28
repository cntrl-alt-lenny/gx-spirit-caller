#include "../game/library_objects.h"

extern void *NNS_G3dGetResDataByName(const G3dDictionary *dict, const G3dResName *name);
extern void bindMdlPltt_Internal_(G3dMaterialSet *materials, G3dBindList *list, G3dTex *tex,
    G3dPlttDictData *data);

/* Gives the materials of a model the addresses of their palettes. Returns 0 when a palette name is
 * not in the texture resource. */
int NNS_G3dBindMdlPltt(G3dModel *model, G3dTex *tex) {
    G3dMaterialSet *materials = (G3dMaterialSet *)((char *)model + model->materialOffset);
    G3dDictionary *dict = (G3dDictionary *)((char *)materials + materials->plttDictOffset);
    unsigned int i;
    int ok = 1;

    for (i = 0; i < dict->entryCount; i++) {
        G3dDictEntries *entries = (G3dDictEntries *)((char *)dict + dict->entriesOffset);
        void *found = NNS_G3dGetResDataByName(
            (G3dDictionary *)((char *)tex + tex->plttDictOffset),
            (G3dResName *)((char *)entries + entries->namesOffset + i * sizeof(G3dResName)));

        if (found != 0) {
            unsigned short offset = dict->entriesOffset;
            unsigned short entrySize = *(unsigned short *)((char *)dict + offset);
            G3dBindList *list = (G3dBindList *)((char *)dict + offset + 4 + entrySize * i);

            if (!(list->flags & 1)) {
                bindMdlPltt_Internal_(materials, list, tex, found);
            }
        } else {
            ok = 0;
        }
    }
    return ok;
}
