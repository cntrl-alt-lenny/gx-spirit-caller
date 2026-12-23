/* NNS_G2dInitOamManagerModule: nine straight-line fill calls.
 *
 *   MIi_CpuClear16(val, dest, size) -- val=r0, dest=r1, size=r2
 *   (confirmed by sibling NNSi_G2dSrtcSetInitialValue.c).
 *
 *   (0xc0,   data_021a0914, 0x400)
 *   (0xc0,   data_021a0e54, 0x400)
 *   (0xc0,   data_021a1394, 0x400)
 *   (0xffff, data_021a0814, 0x100)
 *   (0xffff, data_021a0d54, 0x100)
 *   (0xffff, data_021a1294, 0x100)
 *   (0xffff, data_021a0d14, 0x40)
 *   (0xffff, data_021a1254, 0x40)
 *   (0xffff, data_021a1794, 0x40)
 *
 * stmfd{lr}+sub sp,#4 prologue => legacy_sp3 routing (*.legacy_sp3.c).
 */

#include <nitro/mi.h>

extern char data_021a0814[];
extern char data_021a0914[];
extern char data_021a0d14[];
extern char data_021a0d54[];
extern char data_021a0e54[];
extern char data_021a1254[];
extern char data_021a1294[];
extern char data_021a1394[];
extern char data_021a1794[];

void NNS_G2dInitOamManagerModule(void) {
    MIi_CpuClear16(0xc0,   data_021a0914, 0x400);
    MIi_CpuClear16(0xc0,   data_021a0e54, 0x400);
    MIi_CpuClear16(0xc0,   data_021a1394, 0x400);
    MIi_CpuClear16(0xffff, data_021a0814, 0x100);
    MIi_CpuClear16(0xffff, data_021a0d54, 0x100);
    MIi_CpuClear16(0xffff, data_021a1294, 0x100);
    MIi_CpuClear16(0xffff, data_021a0d14, 0x40);
    MIi_CpuClear16(0xffff, data_021a1254, 0x40);
    MIi_CpuClear16(0xffff, data_021a1794, 0x40);
}
