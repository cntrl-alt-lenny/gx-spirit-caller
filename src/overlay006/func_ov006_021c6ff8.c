/* func_ov006_021c6ff8 (ov006, D) - paired MMIO bic/orr setup (regs +0/+2 at
 * 0x0400000c, store-order), then a linear VRAM/DMA config sequence using two
 * base-pointer getters. Returns 1. */
#include <nitro/gx_load.h>
#include <nitro/mi.h>
#include <nitro/g2.h>

extern char data_020b4728[];
extern void func_02001d0c(void *p, int a, int b);
extern void func_02001e94(void *p, int a, int b, int c);

int func_ov006_021c6ff8(char *obj) {
    volatile unsigned short *reg = (volatile unsigned short *)0x0400000c;
    reg[0] = reg[0] & ~3;
    reg[0] = (reg[0] & 0x43) | 0xe00;
    reg[1] = reg[1] & ~3;
    reg[1] = (reg[1] & 0x43) | 0xf00;
    MIi_CpuClearFast(0, G2_GetBG2ScrPtr(), 0x800);
    MIi_CpuClearFast(0, G2_GetBG3ScrPtr(), 0x800);
    func_02001d0c(obj + 4, 0x20, 3);
    func_02001e94(obj + 4, G2_GetBG2ScrPtr(), 1, 1);
    func_02001d0c(obj + 4, 0x20, 2);
    func_02001e94(obj + 4, (char *)G2_GetBG3ScrPtr() + 0x580, 0x61, 2);
    func_02001d0c(obj + 4, 0x13, 0x13);
    func_02001e94(obj + 4, (char *)G2_GetBG3ScrPtr() + 0xd8, 0xa1, 2);
    GX_LoadBGPltt(data_020b4728, 0x20, 0x20);
    GX_LoadBGPltt(data_020b4728, 0x40, 0x20);
    return 1;
}
