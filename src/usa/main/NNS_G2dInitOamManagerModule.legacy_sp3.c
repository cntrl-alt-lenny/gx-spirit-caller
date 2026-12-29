#include <nnsys/g2d.h>
#include <nitro/mi.h>

extern char gNNS_G2dOamManagerBuffers[];
extern char gNNS_G2dOamManagerBuffers_Oam0[];
extern char gNNS_G2dOamManagerBuffers_AffineOwners0[];
extern char gNNS_G2dOamManagerBuffer1[];
extern char gNNS_G2dOamManagerBuffers_Oam1[];
extern char gNNS_G2dOamManagerBuffers_AffineOwners1[];
extern char gNNS_G2dOamManagerBuffer2[];
extern char gNNS_G2dOamManagerBuffers_Oam2[];
extern char gNNS_G2dOamManagerBuffers_AffineOwners2[];

void NNS_G2dInitOamManagerModule(void) {
    MIi_CpuClear16(0xc0,   gNNS_G2dOamManagerBuffers_Oam0, 0x400);
    MIi_CpuClear16(0xc0,   gNNS_G2dOamManagerBuffers_Oam1, 0x400);
    MIi_CpuClear16(0xc0,   gNNS_G2dOamManagerBuffers_Oam2, 0x400);
    MIi_CpuClear16(0xffff, gNNS_G2dOamManagerBuffers, 0x100);
    MIi_CpuClear16(0xffff, gNNS_G2dOamManagerBuffer1, 0x100);
    MIi_CpuClear16(0xffff, gNNS_G2dOamManagerBuffer2, 0x100);
    MIi_CpuClear16(0xffff, gNNS_G2dOamManagerBuffers_AffineOwners0, 0x40);
    MIi_CpuClear16(0xffff, gNNS_G2dOamManagerBuffers_AffineOwners1, 0x40);
    MIi_CpuClear16(0xffff, gNNS_G2dOamManagerBuffers_AffineOwners2, 0x40);
}
