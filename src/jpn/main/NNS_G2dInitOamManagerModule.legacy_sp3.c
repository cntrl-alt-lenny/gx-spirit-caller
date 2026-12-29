#include "../game/oam_buffers.h"
#include <nnsys/g2d.h>
#include <nitro/mi.h>

void NNS_G2dInitOamManagerModule(void) {
    MIi_CpuClear16(0xc0,   gNNS_G2dOamManagerBuffers_Oam0, sizeof(gNNS_G2dOamManagerBuffers_Oam0));
    MIi_CpuClear16(0xc0,   gNNS_G2dOamManagerBuffers_Oam1, sizeof(gNNS_G2dOamManagerBuffers_Oam1));
    MIi_CpuClear16(0xc0,   gNNS_G2dOamManagerBuffers_Oam2, sizeof(gNNS_G2dOamManagerBuffers_Oam2));
    MIi_CpuClear16(0xffff, gNNS_G2dOamManagerBuffers[0].spriteOwner,
        sizeof(gNNS_G2dOamManagerBuffers[0].spriteOwner));
    MIi_CpuClear16(0xffff, gNNS_G2dOamManagerBuffer1, sizeof(gNNS_G2dOamManagerBuffer1));
    MIi_CpuClear16(0xffff, gNNS_G2dOamManagerBuffer2, sizeof(gNNS_G2dOamManagerBuffer2));
    MIi_CpuClear16(0xffff, gNNS_G2dOamManagerBuffers_AffineOwners0,
        sizeof(gNNS_G2dOamManagerBuffers_AffineOwners0));
    MIi_CpuClear16(0xffff, gNNS_G2dOamManagerBuffers_AffineOwners1,
        sizeof(gNNS_G2dOamManagerBuffers_AffineOwners1));
    MIi_CpuClear16(0xffff, gNNS_G2dOamManagerBuffers_AffineOwners2,
        sizeof(gNNS_G2dOamManagerBuffers_AffineOwners2));
}
