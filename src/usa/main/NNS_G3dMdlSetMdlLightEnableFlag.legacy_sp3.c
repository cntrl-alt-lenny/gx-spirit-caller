#include "../game/model_resources.h"
#include "../game/library_objects.h"

/* Sets the lights (bits 0-3 of the polygon attributes) of one material of a model. */
void NNS_G3dMdlSetMdlLightEnableFlag(G3dModel *model, int material, int lights) {
    char *materials = (char *)model + model->materialOffset;
    int offset = ((G3dMaterialSet *)materials)->materials.entriesOffset;
    char *dict = (char *)&((G3dMaterialSet *)materials)->materials;
    G3dDictEntries *entries = (G3dDictEntries *)(dict + offset);
    unsigned char *entry = entries->data + entries->entrySize * material;
    G3dMaterial *data = (G3dMaterial *)(materials + *(int *)entry);
    unsigned int attr = data->polygonAttr;

    attr = (attr & ~0xf) | lights;
    data->polygonAttr = attr;
}
