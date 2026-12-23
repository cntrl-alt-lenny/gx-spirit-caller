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

extern const PalettePath data_ov004_02209448;
extern const MapPath data_ov004_02209460;
extern const char data_ov004_0220ab34[];
extern const char data_ov004_0220ab4c[];
extern void *data_ov004_02293b74;
extern void DWCi_BM_GetWiFiInfo(ConsoleIdentity *rec);

void func_ov004_021ea1a8(void) {
    PalettePath palette = data_ov004_02209448;
    MapPath map = data_ov004_02209460;
    ConsoleIdentity rec;
    Palette *src;
    Palette *dst;
    int i;
    Palette *palettes;

    func_ov004_021e3b10(data_ov004_0220ab34, GX_LoadBG2Char);
    func_ov004_021e3b10(data_ov004_0220ab4c, GX_LoadBG2Scr);
    data_ov004_02293b74 = func_ov004_021fdd74(func_ov004_021e3b58(map.name), 0, 4);
    palettes = func_ov004_021fdd74(func_ov004_021e3b58(palette.name), 0, 4);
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
    func_ov004_021fdd38(palettes);

    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & ~3) | 3;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & ~3) | 3;
    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & ~3) | 3;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & ~3) | 3;
}
