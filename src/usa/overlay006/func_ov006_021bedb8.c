#include <nitro/g2.h>
#include <nitro/gx_load.h>
#include <nitro/mi.h>

typedef unsigned short u16;
typedef unsigned int u32;

struct Hw100e {
    volatile u16 ctrl;
    char _pad[0xc];
};
#define HW_100E (*(struct Hw100e *)0x0400100e)
#define HW_100E_FIELD_E (*(volatile u32 *)((char *)0x0400100e + 0xe))

extern void func_02001cec(char *a, int b, int c);
extern void func_02001e74(char *a, int b, int c, int d);
extern char data_020b4634[];

int func_ov006_021bedb8(char *arg0) {
    HW_100E.ctrl = (HW_100E.ctrl & ~3) | 2;
    HW_100E.ctrl = (HW_100E.ctrl & 0x43) | 0x218 | 0x400;
    HW_100E_FIELD_E = 0x30000;

    MIi_CpuClearFast(0, G2S_GetBG3ScrPtr(), 0x640);
    func_02001cec(arg0 + 4, 0x20, 0x19);
    func_02001e74(arg0 + 4, G2S_GetBG3ScrPtr(), 2, 1);
    MIi_CpuClearFast(0, G2S_GetBG3CharPtr() + 0x40, 0x6400);
    GXS_LoadBGPltt(data_020b4634, 0x20, 0x20);
    return 1;
}
