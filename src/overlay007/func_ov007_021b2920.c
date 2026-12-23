/* func_ov007_021b2920: bring up the sub-screen BG3 for the board. Program its
 * BGCNT at 0x0400100e (priority 2; then char/screen-base + 256-color + mosaic),
 * clear its scroll, load the font cell config (func_02001d0c) and a VRAM bank
 * (G2S_GetBG3ScrPtr -> func_02001e94), and DMA the default palette
 * (GXS_LoadBGPltt). Returns 1.
 */

#include <nitro/g2.h>
#include <nitro/gx_load.h>

extern void func_02001d0c(int a, int b, int c);
extern void func_02001e94(int a, int b, int c, int d);
extern char data_020b4728[];

int func_ov007_021b2920(int a0) {
    volatile unsigned short *p = (volatile unsigned short *)0x400100e;
    *p = (*p & ~3) | 2;
    *p = (*p & 0x43) | 0x204 | 0x400;
    *(int *)((char *)p + 0xe) = 0;
    func_02001d0c(a0, 0x20, 0x18);
    func_02001e94(a0, G2S_GetBG3ScrPtr(), 0, 0xf);
    GXS_LoadBGPltt(data_020b4728, 0x1e0, 0x20);
    return 1;
}
