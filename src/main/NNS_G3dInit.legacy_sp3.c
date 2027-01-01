/* Starts the 3D library. The geometry engine then raises its interrupt when its queue is empty. */
#include "game/display_load.h"
#include "game/hw_registers.h"
#include "game/model_resources.h"
#include <nnsys/g3d_glb.h>

void NNS_G3dInit(void) {
    volatile unsigned *reg = &REG_GXSTAT;

    G3X_Init();
    NNS_G3dGlbInit();
    *reg = (*reg & ~0xc0000000u) | 0x80000000u;
}
