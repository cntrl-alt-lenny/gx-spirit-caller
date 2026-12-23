#include "ov004_wifi.h"

typedef struct {
    char text[0x16];
} Ov004Path_021f4f98;

extern Ov004Path_021f4f98 data_ov004_022094a4;
extern char data_ov004_0220aca0[];
extern char data_ov004_0220acb4[];
extern char data_ov004_0220accc[];
extern char data_ov004_0220ace4[];

void func_ov004_021f4d38(void)
{
    Ov004Path_021f4f98 path = data_ov004_022094a4;

    func_ov004_021e38fc(data_ov004_0220aca0, GX_LoadOBJPltt);
    func_ov004_021e38fc(data_ov004_0220acb4, GX_LoadBG2Char);
    func_ov004_021e38fc(data_ov004_0220accc, GX_LoadBGPltt);
    func_ov004_021e38fc(data_ov004_0220ace4, GX_LoadBG2Scr);
    data_ov004_02293994->background = func_ov004_021fdb14(func_ov004_021e3944(path.text), 0, 4);
    func_ov004_021ff630(1, 0x10);
    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & ~3) | 3;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & ~3) | 3;
    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & ~3) | 3;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & ~3) | 3;
}
