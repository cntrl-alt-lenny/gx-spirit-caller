#include "../game/model_resources.h"
#include "../game/library_objects.h"

/* Sets the cull mode (bits 6-7 of the polygon attributes) of one material of a model. */
void NNS_G3dMdlSetMdlCullMode(G3dModel *model, int material, int cull) {
    char *materials = (char *)model + model->materialOffset;
    int offset = ((G3dMaterialSet *)materials)->materials.entriesOffset;
    char *dict = (char *)&((G3dMaterialSet *)materials)->materials;
    G3dDictEntries *entries = (G3dDictEntries *)(dict + offset);
    unsigned char *entry = entries->data + entries->entrySize * material;
    G3dMaterial *data = (G3dMaterial *)(materials + *(int *)entry);
    unsigned int attr = data->polygonAttr;

    attr = (attr & ~0xc0) | (cull << 6);
    data->polygonAttr = attr;
}
