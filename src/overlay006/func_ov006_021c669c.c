#include <nitro/gx_load.h>
#include <nitro/mi.h>
#include <nitro/g2.h>

extern char data_ov006_021cb7e0[];
extern char data_ov006_021cb800[];
extern void func_02001d0c(void *p, int a, int b);
extern void func_02001e94(void *p, int a, int b, int c);

int func_ov006_021c669c(char *obj) {
    volatile unsigned short *reg = (volatile unsigned short *)0x0400100e;
    *reg = (*reg & ~3) | 2;
    *reg = (*reg & 0x43) | 0x218 | 0x400;
    *(volatile unsigned int *)(0x0400100e + 0xe) = 0;
    MIi_CpuClearFast(0, G2S_GetBG3ScrPtr(), 0x800);
    func_02001d0c(obj + 8, 0x20, 3);
    func_02001e94(obj + 8, G2S_GetBG3ScrPtr(), 2, 4);
    func_02001d0c(obj + 8, 0x20, 0x12);
    func_02001e94(obj + 8, (char *)G2S_GetBG3ScrPtr() + 0xc0, 0x62, 5);
    MIi_CpuClearFast(0, G2S_GetBG3CharPtr() + 0x40, 0xc00);
    MIi_CpuClearFast(0, G2S_GetBG3CharPtr() + 0xc40, 0x4800);
    GXS_LoadBGPltt(data_ov006_021cb7e0, 0x80, 0x20);
    GXS_LoadBGPltt(data_ov006_021cb800, 0xa0, 0x20);
    return 1;
}
