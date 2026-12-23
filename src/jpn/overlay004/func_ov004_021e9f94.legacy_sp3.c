#include "ov004_wifi.h"

typedef struct {
    char name[22];
} PalettePath;

typedef struct {
    char name[23];
} MapPath;

typedef struct {
    u16 colours[16];
} Palette;

extern const PalettePath data_ov004_022091e8;
extern const MapPath data_ov004_02209200;
extern const char data_ov004_0220a8d4[];
extern const char data_ov004_0220a8ec[];
extern void *data_ov004_02293914;
extern void DWCi_BM_GetWiFiInfo(ConsoleIdentity *rec);

void func_ov004_021e9f94(void) {
    PalettePath palette = data_ov004_022091e8;
    MapPath map = data_ov004_02209200;
    ConsoleIdentity rec;
    Palette *src;
    Palette *dst;
    int i;
    Palette *palettes;

    func_ov004_021e38fc(data_ov004_0220a8d4, GX_LoadBG2Char);
    func_ov004_021e38fc(data_ov004_0220a8ec, GX_LoadBG2Scr);
    data_ov004_02293914 = func_ov004_021fdb14(func_ov004_021e3944(map.name), 0, 4);
    palettes = func_ov004_021fdb14(func_ov004_021e3944(palette.name), 0, 4);
    DWCi_BM_GetWiFiInfo(&rec);
    if (rec.id == 0) {
        src = &palettes[6];
        dst = &palettes[2];
        for (i = 0; i < 2; i++) {
            func_02094688(src, dst, sizeof(Palette));
            src++;
            dst++;
        }
    }
    DC_FlushRange(palettes, 0x200);
    GX_LoadBGPltt(palettes, 0, 0x200);
    func_ov004_021fdad8(palettes);

    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & ~3) | 3;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & ~3) | 3;
    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & ~3) | 3;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & ~3) | 3;
}
