#include "../game/library_objects.h"

/* The model block of a resource file. */
typedef struct ModelSet {
    unsigned int signature;
    unsigned int size;
    G3dDictionary models; /* 0x08: the data of an entry is the offset of a model */
} ModelSet;

extern int NNS_G3dBindMdlTex(G3dModel *model, G3dTex *tex);
extern int NNS_G3dBindMdlPltt(G3dModel *model, G3dTex *tex);

/* Binds the textures and palettes of every model; 0 if any name was not found. */
int NNS_G3dBindMdlSet(ModelSet *modelSet, G3dTex *tex) {
    unsigned int i;
    int ok = 1;

    for (i = 0; i < modelSet->models.entryCount; i++) {
        unsigned short offset = modelSet->models.entriesOffset;
        G3dDictEntries *entries = (G3dDictEntries *)((char *)&modelSet->models + offset);
        unsigned int modelOffset = *(unsigned int *)(entries->data + entries->entrySize * i);
        G3dModel *model = (G3dModel *)((char *)modelSet + modelOffset);

        ok &= NNS_G3dBindMdlTex(model, tex);
        ok &= NNS_G3dBindMdlPltt(model, tex);
    }
    return ok;
}
