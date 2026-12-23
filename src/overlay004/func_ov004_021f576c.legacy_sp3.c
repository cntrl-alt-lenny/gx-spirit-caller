#include "ov004_wifi.h"

typedef struct {
    char name[22];
} PathName;

extern const PathName data_ov004_022097b0;
extern const char data_ov004_0220af58[];
extern const char data_ov004_0220af70[];
extern const char data_ov004_0220af88[];
extern void *data_ov004_02293c04;

void func_ov004_021f576c(void) {
    PathName path = data_ov004_022097b0;

    func_ov004_021e3b10(data_ov004_0220af58, GX_LoadBG2Char);
    func_ov004_021e3b10(data_ov004_0220af70, GX_LoadBGPltt);
    func_ov004_021e3b10(data_ov004_0220af88, GX_LoadBG2Scr);
    data_ov004_02293c04 = func_ov004_021fdd74(func_ov004_021e3b58(path.name), 0, 4);

    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & ~3) | 3;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & ~3) | 3;
    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & ~3) | 3;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & ~3) | 3;
}
