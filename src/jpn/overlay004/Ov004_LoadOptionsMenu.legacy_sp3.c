#include "ov004_wifi.h"

typedef struct {
    char name[22];
} PalettePath;

typedef struct {
    char name[23];
} LitPalettePath;

typedef struct {
    u16 colours[16];
} Palette;

extern const PalettePath gOv004_PathYbBgOptionNcl;
extern const LitPalettePath gOv004_PathYbBgOption1Ncl;
extern const char gOv004_PathJbBgOptionNcg[];
extern const char gOv004_PathJb5OptMenuNsc[];
extern void *gOv004_OptionsMenuLitPalettes;
struct DwcConsoleId;
extern void DWCi_BM_GetWiFiInfo(struct DwcConsoleId *rec);

void Ov004_LoadOptionsMenu(void) {
    PalettePath palette = gOv004_PathYbBgOptionNcl;
    LitPalettePath litPalette = gOv004_PathYbBgOption1Ncl;
    ConsoleIdentity rec;
    Palette *src;
    Palette *dst;
    int i;
    Palette *palettes;

    Ov004_LoadGraphics(gOv004_PathJbBgOptionNcg, GX_LoadBG2Char);
    Ov004_LoadGraphics(gOv004_PathJb5OptMenuNsc, GX_LoadBG2Scr);
    gOv004_OptionsMenuLitPalettes = Ov004_LoadFile(Ov004_GetLanguagePath(litPalette.name), 0, 4);
    palettes = Ov004_LoadFile(Ov004_GetLanguagePath(palette.name), 0, 4);
    DWCi_BM_GetWiFiInfo(&rec);
    if (rec.userId == 0) {
        src = &palettes[6];
        dst = &palettes[2];
        for (i = 0; i < 2; i++) {
            MI_CpuCopyBytes(src, dst, sizeof(Palette));
            src++;
            dst++;
        }
    }
    DC_FlushRange(palettes, 0x200);
    GX_LoadBGPltt(palettes, 0, 0x200);
    Ov004_FreeFile(palettes);

    SET_BG_PRIORITY(REG_DB_BG0CNT, 3);
    SET_BG_PRIORITY(REG_DB_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG2CNT, 3);
}
