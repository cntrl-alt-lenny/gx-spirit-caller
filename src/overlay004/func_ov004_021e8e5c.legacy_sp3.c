#include "ov004_wifi.h"

typedef struct {
    char name[22];
} PathName;

extern const PathName data_ov004_02209418;
extern const char data_ov004_0220aa28[];
extern const char data_ov004_0220aa40[];
extern const char data_ov004_0220aa58[];
extern void *data_ov004_02293b64;

void func_ov004_021e8e5c(void) {
    PathName path = data_ov004_02209418;

    func_ov004_021e3b10(data_ov004_0220aa28, GX_LoadBG2Char);
    func_ov004_021e3b10(data_ov004_0220aa40, GX_LoadBGPltt);
    func_ov004_021e3b10(data_ov004_0220aa58, GX_LoadBG2Scr);
    data_ov004_02293b64 = func_ov004_021fdd74(func_ov004_021e3b58(path.name), 0, 4);

    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & ~3) | 3;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & ~3) | 3;
    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & ~3) | 3;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & ~3) | 3;
}
