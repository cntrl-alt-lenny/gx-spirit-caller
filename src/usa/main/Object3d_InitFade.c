#include "../game/object_fade.h"

#include <nitro/mi.h>

void Object3d_InitFade(void) {
    Fill32(0, &gObject3dFade, sizeof(gObject3dFade));
}
