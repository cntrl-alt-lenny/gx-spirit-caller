#include "ov004_wifi.h"

typedef struct {
    char text[0x16];
} Ov004Path_021f4f98;

extern Ov004Path_021f4f98 data_ov004_02209704;
extern char data_ov004_0220af00[];
extern char data_ov004_0220af14[];
extern char data_ov004_0220af2c[];
extern char data_ov004_0220af44[];

void func_ov004_021f4f98(void)
{
    Ov004Path_021f4f98 path = data_ov004_02209704;

    func_ov004_021e3b10(data_ov004_0220af00, GX_LoadOBJPltt);
    func_ov004_021e3b10(data_ov004_0220af14, GX_LoadBG2Char);
    func_ov004_021e3b10(data_ov004_0220af2c, GX_LoadBGPltt);
    func_ov004_021e3b10(data_ov004_0220af44, GX_LoadBG2Scr);
    data_ov004_02293bf4->background = func_ov004_021fdd74(func_ov004_021e3b58(path.text), 0, 4);
    func_ov004_021ff890(1, 0x10);
    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & ~3) | 3;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & ~3) | 3;
    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & ~3) | 3;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & ~3) | 3;
}
