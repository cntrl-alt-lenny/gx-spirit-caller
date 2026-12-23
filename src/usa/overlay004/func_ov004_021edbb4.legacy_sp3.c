#include "ov004_wifi.h"

typedef struct {
    char name[25];
} PalettePath;

typedef struct {
    char name[22];
} MapPath;

extern const MapPath data_ov004_0220925c;
extern const PalettePath data_ov004_02209274;
extern const char data_ov004_0220a9d4[];
extern void func_0208f970(void *a, int b, u32 c);

void func_ov004_021edbb4(void) {
    PalettePath palette = data_ov004_02209274;
    MapPath map = data_ov004_0220925c;

    func_ov004_021e38fc(data_ov004_0220a9d4, func_0208f970);
    data_ov004_02293954->palette = func_ov004_021fdb14(func_ov004_021e3944(palette.name), 0, 4);
    func_ov004_021f7054(data_ov004_02293954->palette);
    func_ov004_021f700c();
    data_ov004_02293954->map = func_ov004_021fdb14(func_ov004_021e3944(map.name), 0, 4);

    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & ~3) | 3;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & ~3) | 3;
    *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & ~3) | 3;
    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & ~3) | 2;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & ~3) | 3;
    *(volatile u16 *)0x0400000e = (*(volatile u16 *)0x0400000e & ~3) | 2;
}
