/* NNS_G2dInitOamManagerModule: nine straight-line fill calls.
 *
 *   MIi_CpuClear16(val, dest, size) -- val=r0, dest=r1, size=r2
 *   (confirmed by sibling NNSi_G2dSrtcSetInitialValue.c).
 *
 *   (0xc0,   data_021a09f4, 0x400)
 *   (0xc0,   data_021a0f34, 0x400)
 *   (0xc0,   data_021a1474, 0x400)
 *   (0xffff, data_021a08f4, 0x100)
 *   (0xffff, data_021a0e34, 0x100)
 *   (0xffff, data_021a1374, 0x100)
 *   (0xffff, data_021a0df4, 0x40)
 *   (0xffff, data_021a1334, 0x40)
 *   (0xffff, data_021a1874, 0x40)
 *
 * stmfd{lr}+sub sp,#4 prologue => legacy_sp3 routing (*.legacy_sp3.c).
 */

#include <nitro/mi.h>

extern char data_021a08f4[];
extern char data_021a09f4[];
extern char data_021a0df4[];
extern char data_021a0e34[];
extern char data_021a0f34[];
extern char data_021a1334[];
extern char data_021a1374[];
extern char data_021a1474[];
extern char data_021a1874[];

void NNS_G2dInitOamManagerModule(void) {
    MIi_CpuClear16(0xc0,   data_021a09f4, 0x400);
    MIi_CpuClear16(0xc0,   data_021a0f34, 0x400);
    MIi_CpuClear16(0xc0,   data_021a1474, 0x400);
    MIi_CpuClear16(0xffff, data_021a08f4, 0x100);
    MIi_CpuClear16(0xffff, data_021a0e34, 0x100);
    MIi_CpuClear16(0xffff, data_021a1374, 0x100);
    MIi_CpuClear16(0xffff, data_021a0df4, 0x40);
    MIi_CpuClear16(0xffff, data_021a1334, 0x40);
    MIi_CpuClear16(0xffff, data_021a1874, 0x40);
}
