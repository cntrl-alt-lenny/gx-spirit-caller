#include <nitro/mi.h>

extern char gNNS_G2dOamManagerBuffers[];
extern char data_021a0914[];
extern char data_021a0d14[];
extern char gNNS_G2dOamManagerBuffer1[];
extern char gNNS_G2dOamManagerBuffers_Oam1[];
extern char data_021a1254[];
extern char data_021a1294[];
extern char data_021a1394[];
extern char data_021a1794[];

void NNS_G2dInitOamManagerModule(void) {
    MIi_CpuClear16(0xc0,   data_021a0914, 0x400);
    MIi_CpuClear16(0xc0,   gNNS_G2dOamManagerBuffers_Oam1, 0x400);
    MIi_CpuClear16(0xc0,   data_021a1394, 0x400);
    MIi_CpuClear16(0xffff, gNNS_G2dOamManagerBuffers, 0x100);
    MIi_CpuClear16(0xffff, gNNS_G2dOamManagerBuffer1, 0x100);
    MIi_CpuClear16(0xffff, data_021a1294, 0x100);
    MIi_CpuClear16(0xffff, data_021a0d14, 0x40);
    MIi_CpuClear16(0xffff, data_021a1254, 0x40);
    MIi_CpuClear16(0xffff, data_021a1794, 0x40);
}
