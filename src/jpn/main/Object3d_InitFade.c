#include <nitro/mi.h>

extern char gObject3dFade[];

void Object3d_InitFade(void) {
    Fill32(0, gObject3dFade, 0x10);
}
