/* func_0201d8bc: early-out wrapper then jump-table dispatch (cmp #8) forwarding
 * (a0, a2, a3) to one of 9 handlers. case 4 + default fall off the end (bare
 * return, value = leftover) -- so NO trailing 'return 0'. First: if the high
 * 12 bits of a2 are set, tail-call MIi_CpuCopy16(a0, a2, a3). Then an
 * unconditional DC_FlushRange(a0, a3) before dispatch. */

#include <nitro/os_cache.h>

extern int func_0208f908(int a0, int a1, int a2);
extern int GX_LoadBG3Scr(int a0, int a1, int a2);
extern int func_0208f9d8(int a0, int a1, int a2);
extern int GX_LoadBG2Scr(int a0, int a1, int a2);
extern int GXS_LoadBG1Scr(int a0, int a1, int a2);
extern int GX_LoadBG1Scr(int a0, int a1, int a2);
extern int GXS_LoadBG0Scr(int a0, int a1, int a2);
extern int func_0208fbe0(int a0, int a1, int a2);
extern int MIi_CpuCopy16(int a0, int a1, int a2);

int func_0201d8bc(int a0, int sel, int a2, int a3) {
    if (a2 & 0xfff00000) {
        return MIi_CpuCopy16(a0, a2, a3);
    }
    DC_FlushRange(a0, a3);
    switch (sel) {
    case 0: return func_0208fbe0(a0, a2, a3);
    case 1: return GX_LoadBG1Scr(a0, a2, a3);
    case 2: return GX_LoadBG2Scr(a0, a2, a3);
    case 3: return GX_LoadBG3Scr(a0, a2, a3);
    case 5: return GXS_LoadBG0Scr(a0, a2, a3);
    case 6: return GXS_LoadBG1Scr(a0, a2, a3);
    case 7: return func_0208f9d8(a0, a2, a3);
    case 8: return func_0208f908(a0, a2, a3);
    }
    /* case 4 + default: bare return (r0 = DC_FlushRange result), no mov #0 */
}
