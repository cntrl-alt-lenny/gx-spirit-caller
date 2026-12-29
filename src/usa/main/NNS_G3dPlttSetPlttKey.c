#include "../game/model_resources.h"
#include "../game/library_objects.h"

void NNS_G3dPlttSetPlttKey(void *tex, int key) {
    ((G3dTex *)tex)->plttKey = key;
}
