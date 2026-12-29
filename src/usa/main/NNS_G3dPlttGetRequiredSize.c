/* NNS_G3dPlttGetRequiredSize: the size of the palettes in bytes. Leaf. */

#include "../game/model_resources.h"
#include "../game/library_objects.h"

int NNS_G3dPlttGetRequiredSize(G3dTex *tex) {
    return tex->plttSize << 3;
}
