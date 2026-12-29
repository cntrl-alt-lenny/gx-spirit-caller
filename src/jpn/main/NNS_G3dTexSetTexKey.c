#include "../game/model_resources.h"
#include "../game/library_objects.h"

void NNS_G3dTexSetTexKey(G3dTex *tex, int texKey, int tex4x4Key) {
    if (texKey != 0) {
        tex->texKey = texKey;
    }
    if (tex4x4Key != 0) {
        tex->tex4x4Key = tex4x4Key;
    }
}
