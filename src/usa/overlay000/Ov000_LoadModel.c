#include "../game/ov000_core.h"

extern int NNS_G3dResDefaultSetup(void *model);

/* Loads a 3D model and prepares it. */
void *Ov000_LoadModel(const char *path) {
    void *model = File_Load(path, 4, 0);

    NNS_G3dResDefaultSetup(model);
    return model;
}
