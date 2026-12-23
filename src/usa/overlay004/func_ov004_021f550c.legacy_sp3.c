#include "ov004_wifi.h"

typedef struct {
    char name[22];
} PathName;

extern const PathName data_ov004_02209550;
extern const char data_ov004_0220acf8[];
extern const char data_ov004_0220ad10[];
extern const char data_ov004_0220ad28[];
extern void *data_ov004_022939a4;

void func_ov004_021f550c(void) {
    PathName path = data_ov004_02209550;

    func_ov004_021e38fc(data_ov004_0220acf8, GX_LoadBG2Char);
    func_ov004_021e38fc(data_ov004_0220ad10, GX_LoadBGPltt);
    func_ov004_021e38fc(data_ov004_0220ad28, GX_LoadBG2Scr);
    data_ov004_022939a4 = func_ov004_021fdb14(func_ov004_021e3944(path.name), 0, 4);

    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & ~3) | 3;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & ~3) | 3;
    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & ~3) | 3;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & ~3) | 3;
}
