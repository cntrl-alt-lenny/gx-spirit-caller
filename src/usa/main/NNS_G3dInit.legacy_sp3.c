/* NNS_G3dInit: G3X_Init(); NNS_G3dGlbInit(); set MMIO 0x04000600 top bits
 * to 0b10. legacy_sp3 tier (1.2/sp4). */
#include "../game/display_load.h"
#include "../game/model_resources.h"
#include <nnsys/g3d_glb.h>

void NNS_G3dInit(void) {
    volatile unsigned *reg = (volatile unsigned *)0x04000600;

    G3X_Init();
    NNS_G3dGlbInit();
    *reg = (*reg & ~0xc0000000u) | 0x80000000u;
}
