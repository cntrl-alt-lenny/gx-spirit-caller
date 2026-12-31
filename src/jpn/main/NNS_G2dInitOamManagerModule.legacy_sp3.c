#include "../game/oam_buffers.h"
#include <nnsys/g2d.h>
#include <nitro/mi.h>

#define CLEAR(value, table) MIi_CpuClear16(value, table, sizeof(table))

void NNS_G2dInitOamManagerModule(void) {
    CLEAR(0xc0, gNNS_G2dOamManagerBuffers[0].sprites);
    CLEAR(0xc0, gNNS_G2dOamManagerBuffers[1].sprites);
    CLEAR(0xc0, gNNS_G2dOamManagerBuffers[2].sprites);
    CLEAR(0xffff, gNNS_G2dOamManagerBuffers[0].spriteOwner);
    CLEAR(0xffff, gNNS_G2dOamManagerBuffers[1].spriteOwner);
    CLEAR(0xffff, gNNS_G2dOamManagerBuffers[2].spriteOwner);
    CLEAR(0xffff, gNNS_G2dOamManagerBuffers[0].affineOwner);
    CLEAR(0xffff, gNNS_G2dOamManagerBuffers[1].affineOwner);
    CLEAR(0xffff, gNNS_G2dOamManagerBuffers[2].affineOwner);
}
